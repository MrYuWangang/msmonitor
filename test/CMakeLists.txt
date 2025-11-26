# Copyright (c) Meta Platforms, Inc. and affiliates.

cmake_minimum_required(VERSION 3.16)

include(ExternalProject)
set(TOP_DIR ${CMAKE_CURRENT_SOURCE_DIR}/..)

# 设置默认参数
set(PACKAGE "ut" CACHE STRING "Package to build")
set(MODE "all" CACHE STRING "Mode to build")

# 只有当PACKAGE=ut时才构建单元测试
if(PACKAGE STREQUAL "ut")
    # 启用测试
    enable_testing()
    
    # 添加googletest依赖
    include(${TOP_DIR}/test/cmake/third_party/googletest.cmake)
    
    # 包含必要的目录
    include_directories(${TOP_DIR}/dynolog_npu)
    include_directories(${TOP_DIR}/plugin/ipc_monitor)
    include_directories(${TOP_DIR}/third_party/googletest/googletest/include)
    include_directories(${TOP_DIR}/third_party/googletest/googlemock/include)
    
    if(MODE STREQUAL "dynolog_npu" OR MODE STREQUAL "all")
        # 添加plugin/ipc_monitor测试
        add_subdirectory(ut/plugin/ipc_monitor)
    endif()
    
    # 如果需要，可以添加更多的测试模块
    
endif()
