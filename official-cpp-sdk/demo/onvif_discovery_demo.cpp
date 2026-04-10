#include "soapwsddProxy.h"
#include "wsaapi.h"

#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if.h>

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace {

struct DiscoveryResult {
    std::string endpoint_reference;
    std::string types;
    std::string scopes;
    std::string xaddrs;
    unsigned int metadata_version = 0;
    std::string local_ipv4;
};

struct LocalInterface {
    std::string name;
    std::string ipv4;
};

void split_space_separated(const std::string &text, std::vector<std::string> &out) {
    std::size_t start = 0;
    while (start < text.size()) {
        while (start < text.size() && text[start] == ' ') {
            ++start;
        }
        if (start >= text.size()) {
            break;
        }
        std::size_t end = start;
        while (end < text.size() && text[end] != ' ') {
            ++end;
        }
        out.push_back(text.substr(start, end - start));
        start = end + 1;
    }
}

void print_usage(const char *program) {
    std::cout << "用法: " << program << " [timeout_seconds] [types] [local_ipv4]" << std::endl;
    std::cout << "示例1: " << program << std::endl;
    std::cout << "示例2: " << program << " 3 tds:Device" << std::endl;
    std::cout << "示例3: " << program << " 3 tds:Device 192.168.8.107" << std::endl;
    std::cout << "说明: 默认使用 WS-Discovery 2005/04 组播地址 239.255.255.250:3702" << std::endl;
    std::cout << "说明: 不传 local_ipv4 时，会自动遍历所有可用 IPv4 网卡" << std::endl;
}

const Namespace *discovery_namespaces() {
    static const Namespace namespaces[] = {
        {"SOAP-ENV", "http://schemas.xmlsoap.org/soap/envelope/", "http://www.w3.org/*/soap-envelope", nullptr},
        {"SOAP-ENC", "http://schemas.xmlsoap.org/soap/encoding/", "http://www.w3.org/*/soap-encoding", nullptr},
        {"xsi", "http://www.w3.org/2001/XMLSchema-instance", "http://www.w3.org/*/XMLSchema-instance", nullptr},
        {"xsd", "http://www.w3.org/2001/XMLSchema", "http://www.w3.org/*/XMLSchema", nullptr},
        {"wsa", "http://schemas.xmlsoap.org/ws/2004/08/addressing", nullptr, nullptr},
        {"wsdd", "http://schemas.xmlsoap.org/ws/2005/04/discovery", nullptr, nullptr},
        {"tds", "http://www.onvif.org/ver10/device/wsdl", nullptr, nullptr},
        {"tdn", "http://www.onvif.org/ver10/network/wsdl", nullptr, nullptr},
        {nullptr, nullptr, nullptr, nullptr}
    };
    return namespaces;
}

std::vector<LocalInterface> enumerate_local_ipv4_interfaces() {
    std::vector<LocalInterface> interfaces;
    struct ifaddrs *ifaddr = nullptr;
    if (getifaddrs(&ifaddr) != 0) {
        return interfaces;
    }

    std::set<std::string> dedup;
    for (struct ifaddrs *ifa = ifaddr; ifa != nullptr; ifa = ifa->ifa_next) {
        if (!ifa->ifa_addr || ifa->ifa_addr->sa_family != AF_INET) {
            continue;
        }
        if (!(ifa->ifa_flags & IFF_UP) || !(ifa->ifa_flags & IFF_MULTICAST) || (ifa->ifa_flags & IFF_LOOPBACK)) {
            continue;
        }

        char buffer[INET_ADDRSTRLEN] = {};
        auto *addr = reinterpret_cast<struct sockaddr_in *>(ifa->ifa_addr);
        if (!inet_ntop(AF_INET, &addr->sin_addr, buffer, sizeof(buffer))) {
            continue;
        }

        const std::string ipv4 = buffer;
        if (ipv4.rfind("127.", 0) == 0) {
            continue;
        }
        const std::string key = std::string(ifa->ifa_name) + "|" + ipv4;
        if (!dedup.insert(key).second) {
            continue;
        }

        interfaces.push_back(LocalInterface{ifa->ifa_name, ipv4});
    }

    freeifaddrs(ifaddr);
    return interfaces;
}

std::vector<DiscoveryResult> discover_devices_once(int timeout_seconds,
                                                   const std::string &types_filter,
                                                   const std::string &local_ipv4) {
    wsddProxy proxy("soap.udp://239.255.255.250:3702");
    soap_set_namespaces(proxy.soap, discovery_namespaces());
    soap_register_plugin(proxy.soap, soap_wsa);

    proxy.soap->connect_timeout = 3;
    proxy.soap->send_timeout = 3;
    proxy.soap->recv_timeout = timeout_seconds > 0 ? timeout_seconds : 3;
    proxy.soap->connect_flags = SO_BROADCAST;
    proxy.soap->ipv4_multicast_ttl = 1;
    in_addr local_addr {};
    if (!local_ipv4.empty()) {
        if (inet_pton(AF_INET, local_ipv4.c_str(), &local_addr) != 1) {
            std::cerr << "本地 IPv4 地址无效: " << local_ipv4 << std::endl;
            return {};
        }
        proxy.soap->ipv4_multicast_if = reinterpret_cast<char *>(&local_addr);
    }

    wsdd__ProbeType probe;
    soap_default_wsdd__ProbeType(proxy.soap, &probe);
    probe.Types = types_filter.empty() ? nullptr : const_cast<char *>(types_filter.c_str());
    probe.Scopes = nullptr;

    const char *message_id = soap_wsa_rand_uuid(proxy.soap);
    if (!message_id) {
        std::cerr << "生成 MessageID 失败" << std::endl;
        return {};
    }

    if (soap_wsa_request(proxy.soap,
                         message_id,
                         "urn:schemas-xmlsoap-org:ws:2005:04:discovery",
                         "http://schemas.xmlsoap.org/ws/2005/04/discovery/Probe") != SOAP_OK) {
        std::cerr << "初始化 WS-Addressing 请求失败" << std::endl;
        proxy.soap_print_fault(stderr);
        return {};
    }

    if (proxy.send_Probe("soap.udp://239.255.255.250:3702", nullptr, &probe) != SOAP_OK) {
        std::cerr << "发送 Probe 失败" << std::endl;
        proxy.soap_print_fault(stderr);
        return {};
    }

    std::vector<DiscoveryResult> results;
    std::set<std::string> dedup;
    while (true) {
        __wsdd__ProbeMatches response;
        const int ret = proxy.recv_ProbeMatches(response);
        if (ret != SOAP_OK) {
            if (proxy.soap->error == SOAP_EOF) {
                break;
            }
            std::cerr << "接收 ProbeMatches 失败" << std::endl;
            proxy.soap_print_fault(stderr);
            break;
        }

        if (!response.wsdd__ProbeMatches || response.wsdd__ProbeMatches->__sizeProbeMatch <= 0) {
            proxy.destroy();
            continue;
        }

        for (int i = 0; i < response.wsdd__ProbeMatches->__sizeProbeMatch; ++i) {
            wsdd__ProbeMatchType &match = response.wsdd__ProbeMatches->ProbeMatch[i];
            DiscoveryResult result;
            result.endpoint_reference = match.wsa__EndpointReference.Address ? match.wsa__EndpointReference.Address : "";
            result.types = match.Types ? match.Types : "";
            result.scopes = (match.Scopes && match.Scopes->__item) ? match.Scopes->__item : "";
            result.xaddrs = match.XAddrs ? match.XAddrs : "";
            result.metadata_version = match.MetadataVersion;
            result.local_ipv4 = local_ipv4;

            const std::string key = result.endpoint_reference + "|" + result.xaddrs;
            if (dedup.insert(key).second) {
                results.push_back(result);
            }
        }

        proxy.destroy();
    }

    return results;
}

std::vector<DiscoveryResult> discover_devices(int timeout_seconds,
                                              const std::string &types_filter,
                                              const std::string &local_ipv4) {
    if (!local_ipv4.empty()) {
        return discover_devices_once(timeout_seconds, types_filter, local_ipv4);
    }

    const std::vector<LocalInterface> interfaces = enumerate_local_ipv4_interfaces();
    if (interfaces.empty()) {
        std::cerr << "未找到可用于组播探测的本地 IPv4 网卡" << std::endl;
        return {};
    }

    std::cout << "将尝试以下本地 IPv4 接口:" << std::endl;
    for (const LocalInterface &iface : interfaces) {
        std::cout << "  " << iface.name << " -> " << iface.ipv4 << std::endl;
    }

    std::vector<DiscoveryResult> all_results;
    std::set<std::string> dedup;
    for (const LocalInterface &iface : interfaces) {
        std::cout << "正在通过 " << iface.name << " (" << iface.ipv4 << ") 发送探测..." << std::endl;
        std::vector<DiscoveryResult> partial = discover_devices_once(timeout_seconds, types_filter, iface.ipv4);
        for (DiscoveryResult &result : partial) {
            const std::string key = result.endpoint_reference + "|" + result.xaddrs;
            if (dedup.insert(key).second) {
                all_results.push_back(result);
            }
        }
    }

    return all_results;
}

void print_results(const std::vector<DiscoveryResult> &results) {
    if (results.empty()) {
        std::cout << "未发现任何设备" << std::endl;
        return;
    }

    std::cout << "发现设备数量: " << results.size() << std::endl;
    for (std::size_t i = 0; i < results.size(); ++i) {
        const DiscoveryResult &result = results[i];
        std::cout << "[" << i << "]" << std::endl;
        std::cout << "  EndpointReference: " << result.endpoint_reference << std::endl;
        std::cout << "  Types: " << result.types << std::endl;
        std::cout << "  Scopes: " << result.scopes << std::endl;
        std::cout << "  XAddrs: " << result.xaddrs << std::endl;
        std::cout << "  MetadataVersion: " << result.metadata_version << std::endl;
        std::cout << "  响应来源接口: " << (result.local_ipv4.empty() ? "<未知>" : result.local_ipv4) << std::endl;

        std::vector<std::string> addrs;
        split_space_separated(result.xaddrs, addrs);
        for (const std::string &addr : addrs) {
            std::cout << "  可直接用于 onvif_core_demo 的地址: " << addr << std::endl;
        }
    }
}

} // namespace

int main(int argc, char **argv) {
    if (argc >= 2) {
        const std::string arg1 = argv[1];
        if (arg1 == "-h" || arg1 == "--help") {
            print_usage(argv[0]);
            return 0;
        }
    }

    int timeout_seconds = 3;
    if (argc >= 2) {
        timeout_seconds = std::max(1, std::atoi(argv[1]));
    }

    std::string types_filter = "tds:Device";
    if (argc >= 3) {
        types_filter = argv[2];
    }
    std::string local_ipv4;
    if (argc >= 4) {
        local_ipv4 = argv[3];
    }

    std::cout << "开始通过 WS-Discovery 搜索设备" << std::endl;
    std::cout << "组播地址: soap.udp://239.255.255.250:3702" << std::endl;
    std::cout << "超时(秒): " << timeout_seconds << std::endl;
    std::cout << "类型过滤: " << (types_filter.empty() ? "<空>" : types_filter) << std::endl;
    std::cout << "本地发送接口: " << (local_ipv4.empty() ? "<自动遍历全部可用 IPv4 网卡>" : local_ipv4) << std::endl;

    const std::vector<DiscoveryResult> results = discover_devices(timeout_seconds, types_filter, local_ipv4);
    print_results(results);
    return results.empty() ? 1 : 0;
}
