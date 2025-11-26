# Copyright (c) Meta Platforms, Inc. and affiliates.

cmake_minimum_required(VERSION 3.16)

# 测试用例列表
set(TEST_SOURCES
    test_DynoLogNpuMonitor.cpp
)

file(GLOB_RECURSE IPC_SOURCES
    $ENV{MSMONITOR_TOP_DIR}/plugin/ipc_monitor/*.cpp
)

# 为每个测试文件创建测试目标
foreach(TEST_SOURCE ${TEST_SOURCES})
    # 获取测试文件名（不含扩展名）
    get_filename_component(TEST_NAME ${TEST_SOURCE} NAME_WE)
    
    # 创建测试可执行文件
    add_executable(${TEST_NAME} ${TEST_SOURCE}
        ${IPC_SOURCES}
    )
    
    # 只链接gtest和gtest_main
    # target_link_libraries(${TEST_NAME} PRIVATE
    #     gtest
    #     gtest_main
    # )
    
    # 添加测试到CTest
    add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
    
    # 设置编译选项
    target_compile_options(${TEST_NAME} PRIVATE
        -fPIC
        -fstack-protector-all
        -ftrapv
    )
    
    # 设置链接选项
    target_link_options(${TEST_NAME} PRIVATE
        -Wl,-z,relro,-z,now,-z,noexecstack
    )
    
    # 设置包含目录
    target_include_directories(${TEST_NAME} PRIVATE
        $ENV{MSMONITOR_TOP_DIR}
        $ENV{MSMONITOR_TOP_DIR}/plugin
        $ENV{MSMONITOR_TOP_DIR}/plugin/ipc_monitor
        $ENV{MSMONITOR_TOP_DIR}/plugin/ipc_monitor/utils
        $ENV{MSMONITOR_TOP_DIR}/plugin/third_party/securec
    )
endforeach()