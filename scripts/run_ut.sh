#!/bin/bash

# 定义TOP_DIR为脚本所在目录的父目录
TOP_DIR=$(dirname "$(dirname "$(realpath "$0")")")

echo "TOP_DIR: $TOP_DIR"

export LD_LIBRARY_PATH=${TOP_DIR}/plugin/stub:$LD_LIBRARY_PATH

# 初始化并更新Googletest子模块
echo "Initializing and updating Googletest submodule..."
cd ${TOP_DIR}

# 创建构建目录
mkdir -p ${TOP_DIR}/test/build_llt
cd ${TOP_DIR}/test/build_llt

# 根据参数选择构建模式
if [[ -n "$1" && "$1" == "plugin" ]]; then
    echo "Building plugin tests..."
    cmake ../ -DPACKAGE=ut -DMODE=plugin
elif [[ -n "$1" && "$1" == "dynolog_npu" ]]; then
    echo "Building dynolog_npu tests..."
    cmake ../ -DPACKAGE=ut -DMODE=dynolog_npu
else
    echo "Building all tests..."
    cmake ../ -DPACKAGE=ut -DMODE=all
fi

# 编译测试
make -j$(nproc)

# 运行测试
if ! ./test/build_llt/ut/plugin/ipc_monitor/test_DynoLogNpuMonitor; then
    echo "测试执行失败"
    exit 1
fi
