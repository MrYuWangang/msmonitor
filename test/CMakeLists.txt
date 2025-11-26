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
    include(${TOP_DIR}/test/ut/third_party/googletest.cmake)
    
    # 包含必要的目录
    include_directories(${TOP_DIR}/dynolog_npu)
    
    # 根据MODE参数选择构建的测试
    if(MODE STREQUAL "dynolog_npu" OR MODE STREQUAL "all")
        # 添加dynolog_npu测试
        add_subdirectory(ut/dynolog_npu)
    endif()
    
    # 如果需要，可以添加更多的测试模块
    
endif()
