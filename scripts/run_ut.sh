#!/bin/bash

TOP_DIR=$(dirname "$(dirname "$(realpath "$0")")")
echo "TOP_DIR: $TOP_DIR"

export LD_LIBRARY_PATH=${TOP_DIR}/plugin/stub:$LD_LIBRARY_PATH

cd ${TOP_DIR}
mkdir -p ${TOP_DIR}/test/build_llt
cd ${TOP_DIR}/test/build_llt

if [[ -n "$1" && "$1" == "plugin" ]]; then
    echo "Building plugin tests..."
    cmake ../ -DPACKAGE=ut -DMODE=plugin
else
    echo "Building all tests..."
    cmake ../ -DPACKAGE=ut -DMODE=all
fi

make -j$(nproc)

if ! ./ut/plugin/ipc_monitor/test_DynoLogNpuMonitor; then
    echo "测试执行失败"
    exit 1
fi
