#!/bin/bash

# 定义TOP_DIR为脚本所在目录的父目录
TOP_DIR=$(dirname "$(dirname "$(realpath "$0")")")

echo "TOP_DIR: $TOP_DIR"

# 创建构建目录
mkdir -p ${TOP_DIR}/test/build_llt
cd ${TOP_DIR}/test/build_llt

# 根据参数选择构建模式
if [[ -n "$1" && "$1" == "dynolog_npu" ]]; then
    echo "Building dynolog_npu tests..."
    cmake ../ -DPACKAGE=ut -DMODE=dynolog_npu
else
    echo "Building all tests..."
    cmake ../ -DPACKAGE=ut -DMODE=all
fi

# 编译测试
make -j$(nproc)
