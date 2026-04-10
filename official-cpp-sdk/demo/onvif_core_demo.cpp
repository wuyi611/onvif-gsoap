#include "soapDeviceBindingProxy.h"
#include "soapMediaBindingProxy.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

void apply_common_options(struct soap *soap, const std::string &username, const std::string &password) {
    soap->connect_timeout = 5;
    soap->recv_timeout = 5;
    soap->send_timeout = 5;
    if (!username.empty()) {
        soap->userid = username.c_str();
        soap->passwd = password.c_str();
    }
}

int print_device_information(const std::string &device_xaddr,
                             const std::string &username,
                             const std::string &password) {
    DeviceBindingProxy proxy(device_xaddr.c_str());
    apply_common_options(proxy.soap, username, password);

    _tds__GetDeviceInformation request;
    _tds__GetDeviceInformationResponse response;
    const int result = proxy.GetDeviceInformation(device_xaddr.c_str(), nullptr, &request, &response);
    if (result != SOAP_OK) {
        std::cerr << "调用 GetDeviceInformation 失败" << std::endl;
        proxy.soap_print_fault(stderr);
        return result;
    }

    std::cout << "设备信息" << std::endl;
    std::cout << "  Manufacturer: " << response.Manufacturer << std::endl;
    std::cout << "  Model: " << response.Model << std::endl;
    std::cout << "  FirmwareVersion: " << response.FirmwareVersion << std::endl;
    std::cout << "  SerialNumber: " << response.SerialNumber << std::endl;
    std::cout << "  HardwareId: " << response.HardwareId << std::endl;
    return SOAP_OK;
}

std::string print_capabilities(const std::string &device_xaddr,
                               const std::string &username,
                               const std::string &password) {
    DeviceBindingProxy proxy(device_xaddr.c_str());
    apply_common_options(proxy.soap, username, password);

    _tds__GetCapabilities request;
    _tds__GetCapabilitiesResponse response;
    request.Category.push_back(tt__CapabilityCategory__All);

    const int result = proxy.GetCapabilities(device_xaddr.c_str(), nullptr, &request, &response);
    if (result != SOAP_OK) {
        std::cerr << "调用 GetCapabilities 失败" << std::endl;
        proxy.soap_print_fault(stderr);
        return {};
    }

    std::cout << "能力集地址" << std::endl;
    if (response.Capabilities && response.Capabilities->Device) {
        std::cout << "  Device: " << response.Capabilities->Device->XAddr << std::endl;
    }
    if (response.Capabilities && response.Capabilities->Media) {
        std::cout << "  Media: " << response.Capabilities->Media->XAddr << std::endl;
        return response.Capabilities->Media->XAddr;
    }
    if (response.Capabilities && response.Capabilities->Imaging) {
        std::cout << "  Imaging: " << response.Capabilities->Imaging->XAddr << std::endl;
    }
    if (response.Capabilities && response.Capabilities->PTZ) {
        std::cout << "  PTZ: " << response.Capabilities->PTZ->XAddr << std::endl;
    }
    if (response.Capabilities && response.Capabilities->Events) {
        std::cout << "  Events: " << response.Capabilities->Events->XAddr << std::endl;
    }
    return {};
}

int print_media_profiles(const std::string &media_xaddr,
                         const std::string &username,
                         const std::string &password) {
    if (media_xaddr.empty()) {
        std::cout << "未获取到 Media 服务地址，跳过 GetProfiles 测试" << std::endl;
        return SOAP_OK;
    }

    MediaBindingProxy proxy(media_xaddr.c_str());
    apply_common_options(proxy.soap, username, password);

    _trt__GetProfiles request;
    _trt__GetProfilesResponse response;
    const int result = proxy.GetProfiles(media_xaddr.c_str(), nullptr, &request, &response);
    if (result != SOAP_OK) {
        std::cerr << "调用 GetProfiles 失败" << std::endl;
        proxy.soap_print_fault(stderr);
        return result;
    }

    std::cout << "媒体 Profile 列表" << std::endl;
    if (response.Profiles.empty()) {
        std::cout << "  未返回任何 Profile" << std::endl;
        return SOAP_OK;
    }

    for (std::size_t i = 0; i < response.Profiles.size(); ++i) {
        const tt__Profile *profile = response.Profiles[i];
        if (!profile) {
            continue;
        }
        std::cout << "  [" << i << "] token=" << profile->token
                  << ", name=" << profile->Name;
        if (profile->fixed) {
            std::cout << ", fixed=" << (*profile->fixed ? "true" : "false");
        }
        std::cout << std::endl;
    }
    return SOAP_OK;
}

void print_usage(const char *program) {
    std::cout << "用法: " << program << " <device_service_xaddr> [username] [password]" << std::endl;
    std::cout << "示例: " << program << " http://192.168.1.100/onvif/device_service admin 12345" << std::endl;
}

} // namespace

int main(int argc, char **argv) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    const std::string device_xaddr = argv[1];
    const std::string username = argc >= 3 ? argv[2] : "";
    const std::string password = argc >= 4 ? argv[3] : "";

    std::cout << "设备服务地址: " << device_xaddr << std::endl;
    if (!username.empty()) {
        std::cout << "认证方式: HTTP Basic" << std::endl;
        std::cout << "用户名: " << username << std::endl;
    } else {
        std::cout << "认证方式: 匿名访问" << std::endl;
    }

    if (print_device_information(device_xaddr, username, password) != SOAP_OK) {
        return 2;
    }

    const std::string media_xaddr = print_capabilities(device_xaddr, username, password);
    if (media_xaddr.empty()) {
        return 0;
    }

    if (print_media_profiles(media_xaddr, username, password) != SOAP_OK) {
        return 3;
    }

    return 0;
}
