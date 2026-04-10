# ONVIF 官方核心 C++ 库构建说明

这个目录里放的是基于 ONVIF 官方 `specs` 仓库中的 `WSDL/XSD` 生成并编译出来的 C++ 静态库。

当前已包含的核心服务：

- 设备服务 `ver10/device/wsdl/devicemgmt.wsdl`
- 媒体服务 `ver10/media/wsdl/media.wsdl`
- 媒体服务 2 `ver20/media/wsdl/media.wsdl`
- 成像服务 `ver20/imaging/wsdl/imaging.wsdl`
- 云台服务 `ver20/ptz/wsdl/ptz.wsdl`

说明：

- 原始 `WSDL/XSD` 来源于同级目录下的 `../official-specs`。
- 由于当前工作区内自带的 `gSOAP` 工具不支持直接通过 HTTPS 拉取远端 schema，所以把外部 OASIS 和 W3C 依赖镜像到了本地 `wsdl-local/`。
- 当前静态库没有包含事件服务。其官方 WSDL 依赖额外的 WS-BaseNotification 和 WS-Resource fault 绑定，而当前工作区里较旧的 `gSOAP 2.8.14` 在处理这部分时兼容性较差。
- 详细的构建问题和处理方法见 `TROUBLESHOOTING.md`。
- 目录结构和各目录用途见 `DIRECTORY_STRUCTURE.md`。
- 两个静态库的接口说明见 `API_REFERENCE.md`。

重新生成代码：

```bash
cd /home/wxx/VSCodeProject/onvif/official-cpp-sdk
bash generate_core.sh
bash generate_discovery.sh
```

编译静态库：

```bash
cd /home/wxx/VSCodeProject/onvif/official-cpp-sdk
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

预期产物：

- `build/libonvif_official_core.a`
- `build/onvif_core_demo`
- `build/onvif_discovery_demo`

运行测试 Demo：

```bash
cd /home/wxx/VSCodeProject/onvif/official-cpp-sdk
./build/onvif_core_demo http://192.168.1.100/onvif/device_service
```

带用户名和密码运行：

```bash
cd /home/wxx/VSCodeProject/onvif/official-cpp-sdk
./build/onvif_core_demo http://192.168.1.100/onvif/device_service admin 12345
```

Demo 当前会依次测试：

- `GetDeviceInformation`
- `GetCapabilities`
- `GetProfiles`

说明：

- 这个示例主要用于验证库是否可正常调用 ONVIF 核心接口。
- 当前示例里使用的是 `soap->userid` / `soap->passwd`，也就是 HTTP Basic 方式。
- 如果设备要求更复杂的认证方式，可能需要在后续引入额外的 gSOAP 认证插件支持。

运行设备发现 Demo：

```bash
cd /home/wxx/VSCodeProject/onvif/official-cpp-sdk
./build/onvif_discovery_demo
```

默认行为：

- 不传 `local_ipv4` 时，会自动遍历所有可用的本地 IPv4 组播网卡逐个探测
- 如果只想强制走某一张网卡，再额外传对应的本地 IPv4

指定超时和类型过滤：

```bash
cd /home/wxx/VSCodeProject/onvif/official-cpp-sdk
./build/onvif_discovery_demo 3 tds:Device
```

指定发现包从某张网卡对应的 IPv4 发出：

```bash
cd /home/wxx/VSCodeProject/onvif/official-cpp-sdk
./build/onvif_discovery_demo 3 tds:Device 192.168.8.107
```

说明：

- 当前发现 demo 使用的是 WS-Discovery 2005/04 组播地址 `239.255.255.250:3702`
- 默认类型过滤是 `tds:Device`
- 如果本机有多张网卡，默认会自动遍历全部可用 IPv4 网卡
- 如果你想精确排查某一张网卡，再显式指定对应的本地 IPv4 地址
- 发现结果里会直接打印可用于 `onvif_core_demo` 的 `XAddr`

排障文档：

- 见 [TROUBLESHOOTING.md](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/TROUBLESHOOTING.md)

目录结构说明：

- 见 [DIRECTORY_STRUCTURE.md](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/DIRECTORY_STRUCTURE.md)

接口文档：

- 见 [API_REFERENCE.md](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/API_REFERENCE.md)
