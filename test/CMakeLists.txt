cmake_minimum_required(VERSION 3.16)

set(ENV{MSMONITOR_TOP_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/..)
set(CMAKE_MODULE_PATH "$ENV{MSMONITOR_TOP_DIR}/test/cmake")

# 设置默认参数
set(PACKAGE "ut" CACHE STRING "Package to build")
set(MODE "all" CACHE STRING "Mode to build")

# 只有当PACKAGE=ut时才构建单元测试
if(PACKAGE STREQUAL "ut")
    # 启用测试
    enable_testing()

    find_package(glog MODULE REQUIRED)
    find_package(googletest MODULE REQUIRED)

    # 包含必要的目录
    include_directories($ENV{MSMONITOR_TOP_DIR}/dynolog_npu)
    include_directories($ENV{MSMONITOR_TOP_DIR}/plugin)
    include_directories($ENV{MSMONITOR_TOP_DIR}/third_party/dynolog/third_party/googletest/googletest/include)

    target_link_libraries(IPCMonitor PRIVATE
        ${glog_LIBRARIES}
        ${CMAKE_CURRENT_SOURCE_DIR}/stub/libmspti.so
    )

    if(MODE STREQUAL "dynolog_npu" OR MODE STREQUAL "all")
        # 添加plugin/ipc_monitor测试
        add_subdirectory(ut/plugin/ipc_monitor)
    endif()
    
endif()
