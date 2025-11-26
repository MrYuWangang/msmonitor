// Copyright (c) Meta Platforms, Inc. and affiliates.

#include "gtest/gtest.h"
#include "dynolog_npu/dynolog/src/LibkinetoConfigManager.h"

namespace dynolog {

class LibkinetoConfigManagerTest : public ::testing::Test {
 protected:
  void SetUp() override {
    // 设置测试环境
    manager_ = LibkinetoConfigManager::getInstance();
  }

  void TearDown() override {
    // 清理测试环境
  }

  std::shared_ptr<LibkinetoConfigManager> manager_;
};

// 测试单例获取
TEST_F(LibkinetoConfigManagerTest, GetInstance) {
  auto instance1 = LibkinetoConfigManager::getInstance();
  auto instance2 = LibkinetoConfigManager::getInstance();
  // 验证单例是否正确
  EXPECT_EQ(instance1, instance2);
}

// 测试获取基础配置
TEST_F(LibkinetoConfigManagerTest, GetBaseConfig) {
  std::string baseConfig = manager_->getBaseConfig();
  // 基础配置应该是一个字符串，可能为空
  EXPECT_NO_THROW(manager_->getBaseConfig());
}

// 测试注册libkineto上下文
TEST_F(LibkinetoConfigManagerTest, RegisterLibkinetoContext) {
  std::string jobId = "test_job";
  int32_t pid = 1234;
  int32_t gpu = 0;
  
  // 测试注册
  int32_t result = manager_->registerLibkinetoContext(jobId, pid, gpu);
  EXPECT_GE(result, 0);
}

// 测试进程计数
TEST_F(LibkinetoConfigManagerTest, ProcessCount) {
  std::string jobId = "test_job_count";
  int32_t pid = 5678;
  int32_t gpu = 0;
  
  // 先注册一个进程
  manager_->registerLibkinetoContext(jobId, pid, gpu);
  
  // 测试进程计数
  int count = manager_->processCount(jobId);
  EXPECT_GE(count, 0);
}

// 测试更新和获取NPU状态
TEST_F(LibkinetoConfigManagerTest, UpdateAndGetNpuStatus) {
  NpuStatus status;
  status.status = 0;
  status.currentStep = 100;
  status.startStep = 0;
  status.stopStep = 200;
  status.pid = 9012;
  status.jobId = 1234567890;
  
  // 更新跟踪状态
  manager_->updateNpuStatus(status, kLibkinetoTraceStatus);
  
  // 获取跟踪状态
  NpuStatus traceStatus = manager_->getNpuTraceStatus();
  EXPECT_EQ(traceStatus.status, status.status);
  EXPECT_EQ(traceStatus.currentStep, status.currentStep);
  
  // 更新监控状态
  manager_->updateNpuStatus(status, kLibkinetoMonitorStatus);
  
  // 获取监控状态
  NpuStatus monitorStatus = manager_->getNpuMonitorStatus();
  EXPECT_EQ(monitorStatus.status, status.status);
  EXPECT_EQ(monitorStatus.currentStep, status.currentStep);
}

// 测试obtainOnDemandConfig方法
TEST_F(LibkinetoConfigManagerTest, ObtainOnDemandConfig) {
  std::string jobId = "test_obtain_config";
  std::vector<int32_t> pids = {3456};
  int32_t configType = 0;
  
  // 测试获取按需配置
  std::string config = manager_->obtainOnDemandConfig(jobId, pids, configType);
  // 应该返回一个字符串，可能为空
  EXPECT_NO_THROW(manager_->obtainOnDemandConfig(jobId, pids, configType));
}

// 测试setOnDemandConfig方法
TEST_F(LibkinetoConfigManagerTest, SetOnDemandConfig) {
  std::string jobId = "test_set_config";
  std::set<int32_t> pids = {7890};
  std::string config = "test_config";
  int32_t configType = 0;
  int32_t limit = 1;
  
  // 测试设置按需配置
  GpuProfilerResult result = manager_->setOnDemandConfig(jobId, pids, config, configType, limit);
  // 应该返回一个结果对象
  EXPECT_NO_THROW(manager_->setOnDemandConfig(jobId, pids, config, configType, limit));
}

} // namespace dynolog

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
