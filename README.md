# ONVIF 官方 C++ 生成库

当前仓库已经移除旧的 `libONVIF` 工程，只保留现在使用的官方 WSDL 生成方案。

保留的主要目录：

- [official-cpp-sdk](/home/wxx/VSCodeProject/onvif/official-cpp-sdk)
  作用：当前实际使用的 ONVIF C++ 静态库工程
- [official-specs](/home/wxx/VSCodeProject/onvif/official-specs)
  作用：ONVIF 官方 `WSDL/XSD` 来源
- [gsoap-src](/home/wxx/VSCodeProject/onvif/gsoap-src)
  作用：`gSOAP` 工具链和运行时源码

当前正式产物：

- [libonvif_official_core.a](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/build/libonvif_official_core.a)
- [onvif_core_demo](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/build/onvif_core_demo)

推荐先看：

- [official-cpp-sdk/README.md](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/README.md)
- [official-cpp-sdk/DIRECTORY_STRUCTURE.md](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/DIRECTORY_STRUCTURE.md)
- [official-cpp-sdk/TROUBLESHOOTING.md](/home/wxx/VSCodeProject/onvif/official-cpp-sdk/TROUBLESHOOTING.md)

根目录构建：

```bash
cd /home/wxx/VSCodeProject/onvif
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

这会直接构建当前保留的 `official-cpp-sdk` 工程。
