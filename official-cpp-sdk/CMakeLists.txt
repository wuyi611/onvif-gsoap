cmake_minimum_required(VERSION 3.16)

project(onvif_official_core LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(GSOAP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../gsoap-src/gsoap")

foreach(path
        "${CMAKE_CURRENT_SOURCE_DIR}/generated/soapH.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/discovery-generated/soapH.h"
        "${GSOAP_ROOT}/stdsoap2.cpp"
        "${GSOAP_ROOT}/dom.cpp"
        "${GSOAP_ROOT}/custom/duration.c"
        "${GSOAP_ROOT}/plugin/wsaapi.c")
    if(NOT EXISTS "${path}")
        message(FATAL_ERROR "Missing required source: ${path}")
    endif()
endforeach()

set(ONVIF_OFFICIAL_CORE_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/generated/soapC.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/generated/soapDeviceBindingProxy.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/generated/soapMediaBindingProxy.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/generated/soapMedia2BindingProxy.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/generated/soapImagingBindingProxy.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/generated/soapPTZBindingProxy.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/namespaces.cpp"
    "${GSOAP_ROOT}/stdsoap2.cpp"
    "${GSOAP_ROOT}/dom.cpp"
    "${GSOAP_ROOT}/custom/duration.c"
)

set_source_files_properties("${GSOAP_ROOT}/custom/duration.c" PROPERTIES LANGUAGE CXX)

add_library(onvif_official_core STATIC ${ONVIF_OFFICIAL_CORE_SOURCES})

target_include_directories(onvif_official_core
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/generated"
        "${GSOAP_ROOT}"
        "${GSOAP_ROOT}/custom"
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(onvif_official_core PRIVATE -Wno-vla)
endif()

add_executable(onvif_core_demo
    "${CMAKE_CURRENT_SOURCE_DIR}/demo/onvif_core_demo.cpp"
)

target_link_libraries(onvif_core_demo PRIVATE onvif_official_core)

set(ONVIF_DISCOVERY_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/discovery-generated/soapC.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/discovery-generated/soapwsddProxy.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/discovery_namespaces.cpp"
    "${GSOAP_ROOT}/stdsoap2.cpp"
    "${GSOAP_ROOT}/plugin/wsaapi.c"
)

set_source_files_properties("${GSOAP_ROOT}/plugin/wsaapi.c" PROPERTIES LANGUAGE CXX)

add_library(onvif_ws_discovery_support STATIC ${ONVIF_DISCOVERY_SOURCES})

target_include_directories(onvif_ws_discovery_support
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/discovery-generated"
        "${GSOAP_ROOT}"
        "${GSOAP_ROOT}/plugin"
        "${GSOAP_ROOT}/import"
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(onvif_ws_discovery_support PRIVATE -Wno-vla)
endif()

add_executable(onvif_discovery_demo
    "${CMAKE_CURRENT_SOURCE_DIR}/demo/onvif_discovery_demo.cpp"
)

target_link_libraries(onvif_discovery_demo PRIVATE onvif_ws_discovery_support)
