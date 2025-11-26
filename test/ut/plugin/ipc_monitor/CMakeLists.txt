cmake_minimum_required(VERSION 3.16)

set(TEST_SOURCES
    test_DynoLogNpuMonitor.cpp
)

foreach(TEST_SOURCE ${TEST_SOURCES})
    get_filename_component(TEST_NAME ${TEST_SOURCE} NAME_WE)

    add_executable(${TEST_NAME} ${TEST_SOURCE})

    file(GLOB LIB_DIRS "$ENV{MSMONITOR_TOP_DIR}/plugin/build/lib.*")
    list(LENGTH LIB_DIRS LIB_DIRS_COUNT)
    if(LIB_DIRS_COUNT GREATER 0)
        list(GET LIB_DIRS 0 FIRST_LIB_DIR)
        find_library(IPCMON_LIB
            NAMES IPCMonitor_C
            PATHS ${FIRST_LIB_DIR}/IPCMonitor/lib64
            NO_DEFAULT_PATH
        )
    # find_library(IPCMON_LIB
    #     NAMES IPCMonitor_C
    #     PATHS $ENV{MSMONITOR_TOP_DIR}/plugin/build/lib.linux-aarch64-cpython-39/IPCMonitor/lib64
    #     NO_DEFAULT_PATH
    # )

    target_sources(${TEST_NAME} PRIVATE $ENV{MSMONITOR_TOP_DIR}/test/ut/plugin/ipc_monitor/python_stub.cpp)

    target_link_libraries(${TEST_NAME} PRIVATE
        ${IPCMON_LIB}
        ${glog_LIBRARIES}
        $ENV{MSMONITOR_TOP_DIR}/plugin/stub/libmspti.so
        $ENV{MSMONITOR_TOP_DIR}/third_party/dynolog/third_party/googletest/build/lib/libgtest.a
        $ENV{MSMONITOR_TOP_DIR}/third_party/dynolog/build/dynolog/src/libdynolog_lib.a
    )

    add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})

    target_compile_options(${TEST_NAME} PRIVATE
        -fPIC
        -fstack-protector-all
        -ftrapv
    )

    target_link_options(${TEST_NAME} PRIVATE
        -Wl,-z,relro,-z,now,-z,noexecstack
    )

    target_include_directories(${TEST_NAME} PRIVATE
        $ENV{MSMONITOR_TOP_DIR}
        $ENV{MSMONITOR_TOP_DIR}/plugin
        $ENV{MSMONITOR_TOP_DIR}/plugin/ipc_monitor
        $ENV{MSMONITOR_TOP_DIR}/plugin/ipc_monitor/utils
        $ENV{MSMONITOR_TOP_DIR}/plugin/ipc_monitor/mspti_monitor
        $ENV{MSMONITOR_TOP_DIR}/plugin/third_party/securec/include
    )
endforeach()