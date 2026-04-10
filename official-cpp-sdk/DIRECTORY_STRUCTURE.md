# 目录结构说明

这份文档用来说明当前 ONVIF 官方 C++ 生成库相关目录的作用，以及它们之间的关系。
当前仓库已经移除了旧的 `libONVIF` Qt 工程，只保留现在使用的官方
WSDL 生成方案。

## 总体关系

当前这套构建主要依赖三部分：

- [official-specs](/home/wxx/VSCodeProject/onvif/official-specs)
  作用：ONVIF 官方 `WSDL/XSD` 来源
- [gsoap-src](/home/wxx/VSCodeProject/onvif/gsoap-src)
  作用：`gSOAP` 工具链和运行时源码
- [official-cpp-sdk](/home/wxx/VSCodeProject/onvif/official-cpp-sdk)
  作用：基于官方 `WSDL/XSD` 生成和编译出的本地 C++ 库工程

它们之间的关系是：

1. 从 `official-specs/wsdl` 读取官方 WSDL/XSD
2. 结合 `gsoap-src` 中的 `wsdl2h` 和 `soapcpp2` 生成 C++ 代码
3. 在 `official-cpp-sdk` 目录中完成本地镜像、代码生成、构建和产物输出

## 0. 根目录 `/home/wxx/VSCodeProject/onvif/`

目录：

- [/home/wxx/VSCodeProject/onvif](/home/wxx/VSCodeProject/onvif)

当前根目录的作用：

- 作为整个工程的总入口
- 统一组织 `official-specs`、`gsoap-src`、`official-cpp-sdk`
- 允许直接在根目录执行 `cmake -S . -B build`

当前根目录主要文件和目录：

- [CMakeLists.txt](/home/wxx/VSCodeProject/onvif/CMakeLists.txt)
  作用：根构建入口，当前会直接包含 `official-cpp-sdk`
- [CMakePresets.json](/home/wxx/VSCodeProject/onvif/CMakePresets.json)
  作用：CMake 预设配置，供 IDE 或命令行直接使用
- [README.md](/home/wxx/VSCodeProject/onvif/README.md)
  作用：根目录总说明
- [build](/home/wxx/VSCodeProject/onvif/build)
  作用：根目录默认构建输出目录
- [out](/home/wxx/VSCodeProject/onvif/out)
  作用：额外的 IDE/实验性构建目录，可视作辅助输出目录

说明：

- 现在推荐优先使用根目录 `build/` 作为正式构建输出。
- `official-cpp-sdk/build/` 仍然可以单独使用，但更适合作为子工程独立构建目录。

## 1. `official-specs/`

目录：

- [official-specs](/home/wxx/VSCodeProject/onvif/official-specs)

来源：

- 这是额外拉取的 ONVIF 官方仓库，不是项目原本自带目录。

主要作用：

- 提供 ONVIF 官方原始 `WSDL/XSD`
- 作为当前生成库的“上游源码输入”

关键子目录：

- [official-specs/wsdl](/home/wxx/VSCodeProject/onvif/official-specs/wsdl)
  作用：官方发布的接口定义文件
- [official-specs/wsdl/ver10](/home/wxx/VSCodeProject/onvif/official-specs/wsdl/ver10)
  作用：ONVIF ver10 相关 WSDL/XSD
- [official-specs/wsdl/ver20](/home/wxx/VSCodeProject/onvif/official-specs/wsdl/ver20)
  作用：ONVIF ver20 相关 WSDL/XSD

说明：

- 这里的文件应尽量保持官方原样。
- 如果只是查看协议定义，应优先看这里。

## 2. `gsoap-src/`

目录：

- [gsoap-src](/home/wxx/VSCodeProject/onvif/gsoap-src)

来源：

- 这是额外拉取的 `gSOAP` 源码目录。

主要作用：

- 提供 `wsdl2h` 和 `soapcpp2`
- 提供 `gSOAP` 运行时源码
- 为生成后的 ONVIF C++ 代理代码提供底层支撑

关键子目录：

- [gsoap-src/gsoap/bin](/home/wxx/VSCodeProject/onvif/gsoap-src/gsoap/bin)
  作用：预编译工具目录
- [gsoap-src/gsoap/bin/linux386](/home/wxx/VSCodeProject/onvif/gsoap-src/gsoap/bin/linux386)
  作用：当前实际使用的 Linux 预编译 `wsdl2h` 和 `soapcpp2`
- [gsoap-src/gsoap/import](/home/wxx/VSCodeProject/onvif/gsoap-src/gsoap/import)
  作用：`soapcpp2` 生成时依赖的 import 头文件
- [gsoap-src/gsoap/custom](/home/wxx/VSCodeProject/onvif/gsoap-src/gsoap/custom)
  作用：`duration.c` 等自定义类型支持代码
- [gsoap-src/gsoap/stdsoap2.cpp](/home/wxx/VSCodeProject/onvif/gsoap-src/gsoap/stdsoap2.cpp)
  作用：gSOAP 运行时核心源码
- [gsoap-src/gsoap/dom.cpp](/home/wxx/VSCodeProject/onvif/gsoap-src/gsoap/dom.cpp)
  作用：DOM 相关支持源码

说明：

- 这里是工具链和运行时，不是 ONVIF 官方规范本身。
- 当前构建中直接复用了其中的源码和预编译工具。

## 3. `official-cpp-sdk/`

目录：

- [official-cpp-sdk](/home/wxx/VSCodeProject/onvif/official-cpp-sdk)

主要作用：

- 这是当前实际可编译的 ONVIF C++ 静态库工程目录。
- 它包含：
  - 本地镜像后的 WSDL/XSD
  - 自动生成的 gSOAP C++ 代码
  - CMake 构建文件
  - 最终静态库产物

关键文件：

- [CMakeLists.txt](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/CMakeLists.txt)
  作用：当前静态库工程的构建入口
- [generate_core.sh](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generate_core.sh)
  作用：从官方 WSDL 重新生成核心代码
- [generate_discovery.sh](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generate_discovery.sh)
  作用：重新生成 WS-Discovery 相关代码
- [README.md](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/README.md)
  作用：构建说明
- [API_REFERENCE.md](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/API_REFERENCE.md)
  作用：两个静态库的接口文档
- [TROUBLESHOOTING.md](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/TROUBLESHOOTING.md)
  作用：构建问题和处理方法记录
- [DIRECTORY_STRUCTURE.md](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/DIRECTORY_STRUCTURE.md)
  作用：当前目录结构和目录职责说明
- [onvif_core.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/onvif_core.h)
  作用：`wsdl2h` 生成的中间头文件
- [namespaces.cpp](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/namespaces.cpp)
  作用：补充 `gSOAP` 运行时所需的 `namespaces` 全局符号
- [demo/onvif_core_demo.cpp](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/demo/onvif_core_demo.cpp)
  作用：用于验证库是否能正常访问 ONVIF 设备的运行示例
- [discovery_namespaces.cpp](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/discovery_namespaces.cpp)
  作用：为 discovery 代码补充全局 `namespaces` 映射
- [demo/onvif_discovery_demo.cpp](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/demo/onvif_discovery_demo.cpp)
  作用：通过 WS-Discovery 搜索局域网内 ONVIF 设备的运行示例

## 4. `official-cpp-sdk/wsdl-local/`

目录：

- [official-cpp-sdk/wsdl-local](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/wsdl-local)

主要作用：

- 这是从官方 `official-specs/wsdl` 复制出来并做了“本地构建适配”的镜像目录。
- 它的目标不是替代官方定义，而是让当前这套旧版 `gSOAP` 工具可以顺利生成代码。

和官方 `wsdl` 的主要区别：

- 增加了外部依赖文件的本地副本，例如：
  - `b-2.xsd`
  - `rw-2.wsdl`
  - `ws-addr.xsd`
  - `soap-envelope.xsd`
  - `xmlmime.xsd`
- 把部分远程 `schemaLocation` 和 `location` 改成了本地文件路径

不变的原则：

- 不修改 ONVIF/W3C/OASIS 的命名空间定义
- 不改变协议语义
- 只为了解决当前生成工具的离线/兼容性问题

适用场景：

- 如果要生成代码或调试当前构建流程，看这里
- 如果要核对官方原始协议定义，回到 `official-specs/wsdl`

## 5. `official-cpp-sdk/generated/`

目录：

- [official-cpp-sdk/generated](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated)

主要作用：

- 存放 `soapcpp2` 自动生成的 C++ 代理和序列化代码

当前包含的典型文件：

- [soapH.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapH.h)
  作用：生成后的接口声明
- [soapStub.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapStub.h)
  作用：基础类型定义
- [soapC.cpp](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapC.cpp)
  作用：序列化/反序列化实现
- [soapDeviceBindingProxy.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapDeviceBindingProxy.h)
  作用：设备服务客户端代理
- [soapMediaBindingProxy.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapMediaBindingProxy.h)
  作用：媒体服务客户端代理
- [soapMedia2BindingProxy.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapMedia2BindingProxy.h)
  作用：媒体服务 2 客户端代理
- [soapImagingBindingProxy.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapImagingBindingProxy.h)
  作用：成像服务客户端代理
- [soapPTZBindingProxy.h](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soapPTZBindingProxy.h)
  作用：云台服务客户端代理
- [soap.nsmap](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soap.nsmap)
  作用：命名空间映射表

说明：

- 这些文件属于生成产物，原则上不手工维护。
- 如果上游 WSDL 或生成参数变化，应通过 `generate_core.sh` 重新生成。

## 6. `official-cpp-sdk/discovery-generated/`

目录：

- [official-cpp-sdk/discovery-generated](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/discovery-generated)

主要作用：

- 存放基于 `gsoap-src/gsoap/import/wsdd10.h` 生成的 WS-Discovery 代码

当前包含的典型文件：

- `soapH.h`
- `soapStub.h`
- `soapC.cpp`
- `soapwsddProxy.h`
- `soapwsddProxy.cpp`
- `soap.nsmap`

说明：

- 这套代码和核心 ONVIF 服务代码分开维护，避免 `soapH.h` 文件名冲突。
- 当前 discovery demo 使用的是这套生成代码，而不是 `official-specs` 中的业务 WSDL。

## 7. `official-cpp-sdk/build/`

目录：

- [official-cpp-sdk/build](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/build)

主要作用：

- 存放 CMake 构建输出

关键产物：

- [libonvif_official_core.a](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/build/libonvif_official_core.a)
  作用：最终生成的 ONVIF 官方核心 C++ 静态库
- [libonvif_ws_discovery_support.a](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/build/libonvif_ws_discovery_support.a)
  作用：WS-Discovery 支持静态库
- [onvif_core_demo](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/build/onvif_core_demo)
  作用：测试运行 demo，可直接连接设备做基础接口验证
- [onvif_discovery_demo](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/build/onvif_discovery_demo)
  作用：通过 WS-Discovery 搜索局域网中的 ONVIF 设备

说明：

- 这是当前应优先使用的正式构建产物目录。
- 不建议手工往里面补文件。

## 8. 根目录 `build/`

目录：

- [/home/wxx/VSCodeProject/onvif/build](/home/wxx/VSCodeProject/onvif/build)

主要作用：

- 根目录执行 `cmake -S . -B build` 时的默认输出目录
- 当前推荐的正式构建输出目录

关键子目录：

- [build/official-cpp-sdk](/home/wxx/VSCodeProject/onvif/build/official-cpp-sdk)
  作用：`official-cpp-sdk` 子工程的实际构建输出

当前典型产物：

- [libonvif_official_core.a](/home/wxx/VSCodeProject/onvif/build/official-cpp-sdk/libonvif_official_core.a)
- [libonvif_ws_discovery_support.a](/home/wxx/VSCodeProject/onvif/build/official-cpp-sdk/libonvif_ws_discovery_support.a)
- [onvif_core_demo](/home/wxx/VSCodeProject/onvif/build/official-cpp-sdk/onvif_core_demo)
- [onvif_discovery_demo](/home/wxx/VSCodeProject/onvif/build/official-cpp-sdk/onvif_discovery_demo)

说明：

- 如果你在根目录构建，实际优先看这里的产物。
- 这也是目前文档中更推荐使用的路径。

## 9. `out/`

目录：

- [/home/wxx/VSCodeProject/onvif/out](/home/wxx/VSCodeProject/onvif/out)

主要作用：

- 用于额外的 IDE 或手动实验性构建

说明：

- 当前它不是主要产物目录。
- 如果没有特别需求，可以忽略它，优先使用根目录 `build/`。

## 10. 当前推荐的查看顺序

如果你想快速理解整个工程，推荐按这个顺序看：

1. [README.md](/home/wxx/VSCodeProject/onvif/README.md)
2. [official-cpp-sdk/README.md](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/README.md)
3. [official-cpp-sdk/DIRECTORY_STRUCTURE.md](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/DIRECTORY_STRUCTURE.md)
4. [official-cpp-sdk/API_REFERENCE.md](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/API_REFERENCE.md)
5. [official-cpp-sdk/TROUBLESHOOTING.md](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/TROUBLESHOOTING.md)
6. [official-cpp-sdk/generate_core.sh](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generate_core.sh)
7. [official-cpp-sdk/generate_discovery.sh](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generate_discovery.sh)
8. [official-specs/wsdl](/home/wxx/VSCodeProject/onvif/official-specs/wsdl)
9. [official-cpp-sdk/wsdl-local](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/wsdl-local)
10. [official-cpp-sdk/generated](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated)
11. [official-cpp-sdk/discovery-generated](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/discovery-generated)
12. [build/official-cpp-sdk](/home/wxx/VSCodeProject/onvif/build/official-cpp-sdk)
