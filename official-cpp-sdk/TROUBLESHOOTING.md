# ONVIF 官方 C++ 构建排障记录

这份文档记录了当前 `onvif_official_core` 静态库在基于 ONVIF 官方
`specs` 源码生成和编译过程中遇到的主要问题，以及对应的处理方法。

## 1. ONVIF 官方并没有直接可编译的 C++ SDK

问题：

- ONVIF 官方公开的内容主要是规范文档和 `WSDL/XSD`。
- 官方仓库里没有一个可以直接用 `cmake` 编译的现成 C++ 框架库。

处理方法：

- 把官方 `WSDL/XSD` 作为唯一事实来源。
- 用 `gSOAP` 生成 C++ 客户端代理代码。
- 再把生成代码和 `gSOAP` 运行时一起编译成静态库。

## 2. 工作区里自带的 `gSOAP` 主二进制在 Linux 上不能直接用

问题：

- `gsoap-src/gsoap/src/soapcpp2` 和 `gsoap-src/gsoap/wsdl/wsdl2h` 是
  macOS Mach-O 可执行文件。
- 如果尝试从源码重编，又会卡到旧版 autotools、`aclocal/automake`
  以及缺少 `flex/bison` 的问题。

处理方法：

- 改用仓库里自带的 Linux 32 位预编译工具：
  - `gsoap-src/gsoap/bin/linux386/wsdl2h`
  - `gsoap-src/gsoap/bin/linux386/soapcpp2`
- 这两份二进制在当前环境中可以正常完成代码生成。

## 3. 官方 WSDL 会引用外部 schema，`wsdl2h` 无法直接在线拉取

问题：

- ONVIF 官方 WSDL 会引用外部 OASIS/W3C 文件，例如：
  - `http://docs.oasis-open.org/wsn/b-2.xsd`
  - `http://docs.oasis-open.org/wsrf/rw-2.wsdl`
  - `https://www.w3.org/2005/08/addressing/ws-addr.xsd`
- 当前工作区中可用的 `wsdl2h 2.8.14` 不支持 HTTPS 在线下载，因此直接生成会失败。

处理方法：

- 把需要的外部依赖全部下载到本地 `wsdl-local/`。
- 只改 `schemaLocation=` 和 `location=`，让它们指向本地镜像文件。
- 不要改 XML namespace 本身。

当前自动化脚本：

- `generate_core.sh` 已经把本地镜像和替换流程自动化了。

## 4. 修复远端引用时，不能误改 namespace URI

问题：

- 一开始如果直接做全局 `http -> https` 替换，会把 namespace URI 也一起改掉，比如：
  - `http://www.onvif.org/ver20/media/wsdl`
  - `http://docs.oasis-open.org/wsn/b-2`
- 这样会导致 `wsdl2h` 生成出来的 `QName` 对不上，接着 `soapcpp2`
  在 `onvif_core.h` 上直接报语法错误。

处理方法：

- 只修改资源地址：
  - `schemaLocation`
  - `location`
- 绝对不要修改：
  - `targetNamespace`
  - `xmlns:*`
  - schema 内部的类型命名空间引用

经验规则：

- XML namespace 是标识符，不是下载地址。

## 5. `soapcpp2` 找不到 `custom/duration.h`

问题：

- 第一次运行 `soapcpp2` 时出现：
  `Cannot open file "custom/duration.h"`。

原因：

- 生成头里的 `#import` 路径是相对于 `gSOAP` 根目录解析的，不只是相对于 `import/` 子目录。

处理方法：

- 在 `soapcpp2 -I` 参数里把 `gSOAP` 根目录本身加进去。

当前可用命令：

```bash
../gsoap-src/gsoap/bin/linux386/soapcpp2 \
  -2 -C -j -L -x -n \
  -d generated \
  -I ../gsoap-src/gsoap:../gsoap-src/gsoap/import:. \
  onvif_core.h
```

## 6. `duration.c` 不能按纯 C 方式编译

问题：

- `gsoap-src/gsoap/custom/duration.c` 会包含生成后的 `soapH.h`。
- 而 `soapH.h` 又会包含 `soapStub.h`，其中使用了 C++ STL 头文件，比如 `<vector>`。
- 所以把 `duration.c` 按 C 编译会直接失败。

处理方法：

- 在当前工程里把 `duration.c` 按 C++ 源文件来编译。
- 在 `CMakeLists.txt` 中，已经显式把它标记为 `LANGUAGE CXX`。

## 7. 链接时缺少 `namespaces`

问题：

- `stdsoap2.cpp` 默认会查找全局符号：
  `extern SOAP_NMAC struct Namespace namespaces[];`
- 但生成文件 [soap.nsmap](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/generated/soap.nsmap)
  里定义的是 `soap_namespaces[]`，不是 `namespaces[]`。

处理方法：

- 增加一个很小的桥接源文件：

```cpp
#define soap_namespaces namespaces
#include "generated/soap.nsmap"
```

对应文件：

- [namespaces.cpp](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/namespaces.cpp)

## 8. 事件服务暂时没有并入最终库

问题：

- ONVIF 的事件服务 WSDL 依赖 WS-BaseNotification 和 WS-Resource fault 绑定。
- 在当前工作区使用的老版本 `gSOAP 2.8.14` 下，即便把外部依赖全部本地化后，这部分仍然容易出现 fault binding 兼容问题。

处理方法：

- 先稳定生成并编译核心服务库：
  - Device
  - Media
  - Media2
  - Imaging
  - PTZ
- 当前版本先不把 Event 编进静态库。
- 后续如果要支持 Event，可以单独继续处理：
  - 增加更细的兼容性补丁，或
  - 换用更新版本的 `gSOAP` 工具链。

## 9. 旧版 `gSOAP` 源码在 GCC 13 下会产生大量警告

问题：

- `stdsoap2.cpp`、`dom.cpp` 以及生成出来的 `soapC.cpp` 在现代编译器下会出现很多告警。

处理方法：

- 这些警告在当前构建里不是致命错误。
- 当前 `CMake` 构建已经保证可以正常通过。
- 对生成代码里比较吵的 VLA 告警，当前工程对 GCC/Clang 增加了：
  - `-Wno-vla`

## 10. 当前已验证的构建产物

当前成功生成的静态库是：

- [libonvif_official_core.a](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/build/libonvif_official_core.a)

已完成的验证：

- 已根据 ONVIF 官方 WSDL 成功生成核心 gSOAP 客户端代码。
- 已通过 CMake 编译出静态库。
- 已用最小测试程序完成头文件包含和静态库链接验证。

## 重新构建流程

重新生成代码：

```bash
cd /home/wxx/VSCodeProject/onvif/official-cpp-sdk
bash generate_core.sh
```

重新编译静态库：

```bash
cd /home/wxx/VSCodeProject/onvif/official-cpp-sdk
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```
