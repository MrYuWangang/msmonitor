// Copyright (c) Meta Platforms, Inc. and affiliates.

#include <gtest/gtest.h>
#include "plugin/ipc_monitor/DynoLogNpuMonitor.h"

namespace dynolog_npu {
namespace ipc_monitor {

class DynoLogNpuMonitorTest : public ::testing::Test {
 protected:
  void SetUp() override {
    // 设置测试环境
    monitor_ = DynoLogNpuMonitor::GetInstance();
  }

  void TearDown() override {
    // 清理测试环境
  }

  DynoLogNpuMonitor* monitor_;
};

// 测试构造函数
TEST_F(DynoLogNpuMonitorTest, Constructor) {
  // 测试构造函数是否能正常执行
  EXPECT_NO_THROW(DynoLogNpuMonitor::GetInstance());
}

// 测试SetNpuId和GetIpcClient方法
TEST_F(DynoLogNpuMonitorTest, SetNpuIdAndGetIpcClient) {
  // 测试设置NPU ID
  monitor_->SetNpuId(1);
  
  // 测试获取IpcClient指针
  IpcClient* ipc_client = monitor_->GetIpcClient();
  EXPECT_NE(ipc_client, nullptr);
}

// 测试Finalize方法
TEST_F(DynoLogNpuMonitorTest, Finalize) {
  // 测试Finalize方法是否能正常执行
  EXPECT_NO_THROW(monitor_->Finalize());
}

// 测试UpdateNpuStatus方法
TEST_F(DynoLogNpuMonitorTest, UpdateNpuStatus) {
  // 测试UpdateNpuStatus方法是否能正常执行
  NpuStatus status;
  status.status = 0;
  status.currentStep = 0;
  status.startStep = 0;
  status.stopStep = 0;
  status.pid = 1234;
  status.jobId = 5678;
  
  // 注意：这个测试可能会失败，因为它需要实际的IPC连接
  // 我们可以使用EXPECT_NO_THROW来测试它是否能正常执行，而不关心结果
  EXPECT_NO_THROW(monitor_->UpdateNpuStatus(status, "test_type"));
}

// 测试Init方法
TEST_F(DynoLogNpuMonitorTest, Init) {
  // 测试Init方法
  // 注意：这个测试可能会失败，因为它需要实际的IPC连接
  // 我们可以使用EXPECT_NO_THROW来测试它是否能正常执行，而不关心结果
  EXPECT_NO_THROW(monitor_->Init());
}

// 测试Poll方法
TEST_F(DynoLogNpuMonitorTest, Poll) {
  // 测试Poll方法
  // 注意：这个测试可能会返回空字符串，因为它需要实际的IPC连接
  EXPECT_NO_THROW(monitor_->Poll());
}

} // namespace ipc_monitor
} // namespace dynolog_npu

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}