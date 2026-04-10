# 静态库接口文档

这份文档说明当前工程中两个静态库的公开接口、头文件入口、主要类以及基本使用方式。

当前涉及的两个静态库目标：

- `onvif_official_core`
- `onvif_ws_discovery_support`

说明：

- 这两个库本质上都是基于 `gSOAP` 生成的 C++ 代理代码。
- 对外接口主要以代理类和请求/响应结构体的形式提供。
- 这份文档重点整理“怎么用”，不是逐行展开所有自动生成代码。

## 1. `onvif_official_core`

### 1.1 作用

这个静态库提供 ONVIF 核心业务接口的客户端代理，当前已包含：

- Device
- Media
- Media2
- Imaging
- PTZ

构建目标：

- `onvif_official_core`

典型产物位置：

- [libonvif_official_core.a](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/build/libonvif_official_core.a)
- [libonvif_official_core.a](/home/wxx/VSCodeProject/onvif/build/official-cpp-sdk/libonvif_official_core.a)

### 1.2 头文件入口

建议直接包含具体服务代理头，而不是只包含总头：

- [soapDeviceBindingProxy.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapDeviceBindingProxy.h)
- [soapMediaBindingProxy.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapMediaBindingProxy.h)
- [soapMedia2BindingProxy.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapMedia2BindingProxy.h)
- [soapImagingBindingProxy.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapImagingBindingProxy.h)
- [soapPTZBindingProxy.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapPTZBindingProxy.h)

底层公共类型定义：

- [soapH.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapH.h)
- [soapStub.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapStub.h)

### 1.3 公开 include 目录

链接这个库时，至少需要这些包含目录：

- [generated](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated)
- [gsoap](/home/wxx/VSCodeProject/onvif/gsoap-src/gsoap)
- [custom](/home/wxx/VSCodeProject/onvif/gsoap-src/gsoap/custom)

### 1.4 代理类通用接口

这些代理类的风格基本一致：

- `DeviceBindingProxy`
- `MediaBindingProxy`
- `Media2BindingProxy`
- `ImagingBindingProxy`
- `PTZBindingProxy`

它们通常都提供以下能力：

- 默认构造
- 传入已有 `soap*` 的构造
- 传入 endpoint URL 的构造
- `destroy()`
- `reset()`
- `soap_noheader()`
- `soap_header(...)`
- `soap_fault()`
- `soap_fault_string()`
- `soap_fault_detail()`
- `soap_close_socket()`
- `soap_force_close_socket()`
- `soap_print_fault(FILE*)`

每个代理对象内部都有这几个常用成员：

- `struct soap *soap`
  作用：底层 gSOAP 上下文，可直接设置超时、认证等
- `bool own`
  作用：是否拥有当前 `soap` 上下文
- `const char *soap_endpoint`
  作用：默认服务地址

### 1.5 请求/响应类型命名规则

接口调用普遍遵循下面这种模式：

```cpp
proxy.SomeMethod(
    _namespace__SomeMethod *request,
    _namespace__SomeMethodResponse *response
);
```

或者带 endpoint / soap_action 的重载：

```cpp
proxy.SomeMethod(
    const char *endpoint,
    const char *soap_action,
    _namespace__SomeMethod *request,
    _namespace__SomeMethodResponse *response
);
```

命名空间前缀示例：

- Device: `_tds__...`
- Media: `_trt__...`
- Media2: `_ns1__...`
- Imaging: `_timg__...`
- PTZ: `_tptz__...`

### 1.6 Device 代理接口

代理类：

- [DeviceBindingProxy](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapDeviceBindingProxy.h)

主要用途：

- 设备信息
- 设备能力查询
- 网络配置
- 时间配置
- 用户和安全配置
- 主机名、DNS、NTP、动态 DNS
- 证书、访问策略、系统维护

常用接口示例：

- `GetDeviceInformation`
- `GetCapabilities`
- `GetServices`
- `GetSystemDateAndTime`
- `GetHostname`
- `GetDNS`
- `GetNTP`
- `GetNetworkInterfaces`
- `GetUsers`

返回信息示例：

- [\_tds__GetDeviceInformationResponse](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapStub.h)
  主要字段：
  - `Manufacturer`
  - `Model`
  - `FirmwareVersion`
  - `SerialNumber`
  - `HardwareId`

### 1.7 Media 代理接口

代理类：

- [MediaBindingProxy](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapMediaBindingProxy.h)

主要用途：

- 获取 profile
- 获取视频源/音频源
- 获取流地址
- 获取快照地址
- 获取和配置编码参数
- 获取和配置音视频相关资源

常用接口示例：

- `GetServiceCapabilities`
- `GetProfiles`
- `GetProfile`
- `CreateProfile`
- `GetVideoSources`
- `GetAudioSources`
- `GetSnapshotUri`
- `GetStreamUri`

常见数据类型：

- [tt__Profile](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapStub.h)
  主要字段：
  - `Name`
  - `token`
  - `VideoSourceConfiguration`
  - `VideoEncoderConfiguration`
  - `AudioSourceConfiguration`
  - `AudioEncoderConfiguration`
  - `PTZConfiguration`

### 1.8 Media2 代理接口

代理类：

- [Media2BindingProxy](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapMedia2BindingProxy.h)

主要用途：

- 新版媒体配置接口
- profile 管理
- 新版流地址获取
- 配置项添加、删除、查询

常用接口示例：

- `GetServiceCapabilities`
- `CreateProfile`
- `GetProfiles`
- `AddConfiguration`
- `RemoveConfiguration`
- `DeleteProfile`
- `GetStreamUri`
- `GetSnapshotUri`

适用说明：

- 新设备很多会更偏向 `Media2`
- 旧设备则可能只支持 `Media`

### 1.9 Imaging 代理接口

代理类：

- [ImagingBindingProxy](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapImagingBindingProxy.h)

主要用途：

- 读取成像参数
- 设置成像参数
- 查询成像选项
- 控制聚焦/移动
- 获取成像状态

常用接口示例：

- `GetImagingSettings`
- `SetImagingSettings`
- `GetOptions`
- `Move`
- `Stop`
- `GetStatus`
- `GetPresets`
- `GetCurrentPreset`
- `SetCurrentPreset`

### 1.10 PTZ 代理接口

代理类：

- [PTZBindingProxy](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapPTZBindingProxy.h)

主要用途：

- 云台节点和配置查询
- 预置点管理
- 绝对/相对/连续移动
- 停止移动
- Home 位控制
- 巡航管理

常用接口示例：

- `GetStatus`
- `GetPresets`
- `SetPreset`
- `RemovePreset`
- `GotoPreset`
- `GotoHomePosition`
- `SetHomePosition`
- `ContinuousMove`
- `RelativeMove`
- `AbsoluteMove`
- `Stop`

## 2. `onvif_ws_discovery_support`

### 2.1 作用

这个静态库提供 WS-Discovery 设备发现支持，用于在局域网内搜索 ONVIF 设备。

构建目标：

- `onvif_ws_discovery_support`

说明：

- 当前用的是 `WS-Discovery 2005/04`
- discovery 代码与核心 ONVIF 服务代码分开维护，避免两个 `soapH.h` 冲突

### 2.2 头文件入口

主要入口头：

- [soapwsddProxy.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/discovery-generated/soapwsddProxy.h)

底层公共类型：

- [soapH.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/discovery-generated/soapH.h)
- [soapStub.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/discovery-generated/soapStub.h)

### 2.3 公开 include 目录

链接这个库时，至少需要这些包含目录：

- [discovery-generated](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/discovery-generated)
- [gsoap](/home/wxx/VSCodeProject/onvif/gsoap-src/gsoap)
- [plugin](/home/wxx/VSCodeProject/onvif/gsoap-src/gsoap/plugin)
- [import](/home/wxx/VSCodeProject/onvif/gsoap-src/gsoap/import)

### 2.4 代理类

代理类：

- [wsddProxy](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/discovery-generated/soapwsddProxy.h)

主要能力：

- 发送 `Hello`
- 发送 `Bye`
- 发送 `Probe`
- 接收 `ProbeMatches`
- 发送 `Resolve`
- 接收 `ResolveMatches`

常用接口示例：

- `send_Probe`
- `recv_ProbeMatches`
- `send_Resolve`
- `recv_ResolveMatches`
- `soap_header(...)`
- `soap_fault_string()`
- `soap_fault_detail()`

### 2.5 发现相关数据结构

常用结构体在 [soapStub.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/discovery-generated/soapStub.h) 中：

- `wsdd__ProbeType`
  作用：发送探测请求
  关键字段：
  - `Types`
  - `Scopes`

- `__wsdd__ProbeMatches`
  作用：接收探测响应包装结构

- `wsdd__ProbeMatchesType`
  作用：探测结果集合
  关键字段：
  - `__sizeProbeMatch`
  - `ProbeMatch`

- `wsdd__ProbeMatchType`
  作用：单个设备发现结果
  关键字段：
  - `wsa__EndpointReference`
  - `Types`
  - `Scopes`
  - `XAddrs`
  - `MetadataVersion`

- `wsa__EndpointReferenceType`
  作用：设备的 WS-Addressing 端点引用
  关键字段：
  - `Address`

### 2.6 使用说明

发现库更接近底层接口，通常需要你自己做这些工作：

- 注册 `soap_wsa` 插件
- 设置组播地址
- 设置超时
- 发送 `Probe`
- 循环接收 `ProbeMatches`
- 自己解析返回的 `XAddrs`

当前工程已经提供了更直接可用的示例程序：

- [onvif_discovery_demo.cpp](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/demo/onvif_discovery_demo.cpp)

## 3. 推荐使用方式

### 3.1 核心 ONVIF 接口

推荐直接使用各服务代理类：

- `DeviceBindingProxy`
- `MediaBindingProxy`
- `Media2BindingProxy`
- `ImagingBindingProxy`
- `PTZBindingProxy`

### 3.2 设备发现

推荐直接使用：

- [onvif_discovery_demo](/home/wxx/VSCodeProject/onvif/build/official-cpp-sdk/onvif_discovery_demo)

如果是自己写程序，可以参考：

- [onvif_discovery_demo.cpp](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/demo/onvif_discovery_demo.cpp)

## 4. 最小示例

### 4.1 读取设备信息

```cpp
#include "soapDeviceBindingProxy.h"

int main() {
    DeviceBindingProxy proxy("http://192.168.8.105/onvif/device_service");
    proxy.soap->connect_timeout = 5;
    proxy.soap->recv_timeout = 5;
    proxy.soap->send_timeout = 5;

    _tds__GetDeviceInformation req;
    _tds__GetDeviceInformationResponse resp;
    const int ret = proxy.GetDeviceInformation(&req, &resp);
    if (ret != SOAP_OK) {
        proxy.soap_print_fault(stderr);
        return 1;
    }
    return 0;
}
```

### 4.2 发送 WS-Discovery Probe

```cpp
#include "soapwsddProxy.h"
#include "wsaapi.h"

int main() {
    wsddProxy proxy("soap.udp://239.255.255.250:3702");
    soap_register_plugin(proxy.soap, soap_wsa);

    wsdd__ProbeType probe;
    soap_default_wsdd__ProbeType(proxy.soap, &probe);
    probe.Types = (char *)"tds:Device";

    const char *message_id = soap_wsa_rand_uuid(proxy.soap);
    soap_wsa_request(proxy.soap,
                     message_id,
                     "urn:schemas-xmlsoap-org:ws:2005:04:discovery",
                     "http://schemas.xmlsoap.org/ws/2005/04/discovery/Probe");

    if (proxy.send_Probe("soap.udp://239.255.255.250:3702", NULL, &probe) != SOAP_OK) {
        proxy.soap_print_fault(stderr);
        return 1;
    }
    return 0;
}
```

## 5. 现成 Demo

工程内已经提供了两个示例程序：

- [onvif_core_demo](/home/wxx/VSCodeProject/onvif/build/official-cpp-sdk/onvif_core_demo)
  作用：验证核心 ONVIF 业务接口
- [onvif_discovery_demo](/home/wxx/VSCodeProject/onvif/build/official-cpp-sdk/onvif_discovery_demo)
  作用：验证设备发现接口

如果只是实际使用，优先从这两个 demo 入手，比直接读大体量生成头文件更高效。
