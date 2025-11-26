cmake_minimum_required(VERSION 3.16)

# 测试用例列表
set(TEST_SOURCES
    test_DynoLogNpuMonitor.cpp
)

# 为每个测试文件创建测试目标
foreach(TEST_SOURCE ${TEST_SOURCES})
    # 获取测试文件名（不含扩展名）
    get_filename_component(TEST_NAME ${TEST_SOURCE} NAME_WE)
    
    # 创建测试可执行文件
    add_executable(${TEST_NAME} ${TEST_SOURCE})

    find_library(IPCMON_LIB
        NAMES IPCMonitor_C
        PATHS $ENV{MSMONITOR_TOP_DIR}/plugin/build/lib.linux-aarch64-cpython-39/IPCMonitor/lib64
        NO_DEFAULT_PATH
    )

    target_sources(test_DynoLogNpuMonitor PRIVATE $ENV{MSMONITOR_TOP_DIR}/test/ut/plugin/ipc_monitor/python_stub.cpp)

    target_link_libraries(${TEST_NAME} PRIVATE
        ${IPCMON_LIB}
        ${glog_LIBRARIES}
        $ENV{MSMONITOR_TOP_DIR}/plugin/stub/libmspti.so
        $ENV{MSMONITOR_TOP_DIR}/third_party/dynolog/third_party/googletest/build/lib/libgtest.a
        $ENV{MSMONITOR_TOP_DIR}/third_party/dynolog/build/dynolog/src/libdynolog_lib.a
    )
    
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
        $ENV{MSMONITOR_TOP_DIR}/plugin/ipc_monitor/mspti_monitor
        $ENV{MSMONITOR_TOP_DIR}/plugin/third_party/securec/include
    )
endforeach()