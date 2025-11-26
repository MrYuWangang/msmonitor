// Copyright (c) Meta Platforms, Inc. and affiliates.

#include "gtest/gtest.h"

// 只有在定义了USE_TENSORBOARD时才包含头文件和编写测试
#ifdef USE_TENSORBOARD
#include "dynolog_npu/dynolog/src/DynologTensorBoardLogger.h"

namespace dynolog {

class DynologTensorBoardLoggerTest : public ::testing::Test {
 protected:
  void SetUp() override {
    // 设置测试环境
    // 创建一个临时目录用于测试
    temp_dir_ = "./test_tensorboard_logs";
    std::filesystem::create_directory(temp_dir_);
  }

  void TearDown() override {
    // 清理测试环境
    // 删除临时目录
    std::filesystem::remove_all(temp_dir_);
  }

  std::string temp_dir_;
};

// 测试构造函数和目录验证
TEST_F(DynologTensorBoardLoggerTest, ConstructorAndDirectoryValidation) {
  // 测试使用有效目录初始化
  EXPECT_NO_THROW(DynologTensorBoardLogger logger(temp_dir_));
  
  // 测试使用不存在的目录初始化
  EXPECT_THROW(DynologTensorBoardLogger logger("./non_existent_directory"), std::runtime_error);
  
  // 测试使用文件路径初始化
  std::string temp_file = temp_dir_ + "/test.txt";
  std::ofstream file(temp_file);
  file.close();
  EXPECT_THROW(DynologTensorBoardLogger logger(temp_file), std::runtime_error);
}

// 测试日志记录功能
TEST_F(DynologTensorBoardLoggerTest, LoggingFunctions) {
  DynologTensorBoardLogger logger(temp_dir_);
  
  // 测试记录不同类型的指标
  logger.logInt("int_metric", 123);
  logger.logFloat("float_metric", 3.14f);
  logger.logUint("uint_metric", 456ULL);
  logger.logStr("str_metric", "test_value");
  
  // 测试finalize方法
  // 注意：由于finalize方法依赖于特定的动态指标，我们需要先设置它们
  logger.logStr("deviceId", "0");
  logger.logStr("kind", "Marker");
  logger.logStr("domain", "test_domain");
  logger.logInt("duration", 100);
  
  EXPECT_NO_THROW(logger.finalize());
}

// 测试TensorBoardLoggerManager单例
TEST_F(DynologTensorBoardLoggerTest, TensorBoardLoggerManagerSingleton) {
  // 测试获取单例
  auto logging_guard = TensorBoardLoggerManager::singleton();
  EXPECT_NE(logging_guard.manager, nullptr);
}

// 测试TensorBoardLoggerManager的logPath方法
TEST_F(DynologTensorBoardLoggerTest, TensorBoardLoggerManagerLogPath) {
  // 测试设置和获取日志路径
  std::string test_path = "./test_logs";
  TensorBoardLoggerManager::logPath(test_path);
  // 注意：我们无法直接获取log_path_，但可以通过创建logger来间接测试
  EXPECT_NO_THROW(DynologTensorBoardLogger logger(test_path));
}

} // namespace dynolog

#else // USE_TENSORBOARD not defined

// 如果没有定义USE_TENSORBOARD，创建一个空测试以确保编译通过
class DynologTensorBoardLoggerTest : public ::testing::Test {
};

TEST_F(DynologTensorBoardLoggerTest, NoTensorBoardSupport) {
  // 当没有定义USE_TENSORBOARD时，DynologTensorBoardLogger不可用
  GTEST_SKIP() << "TensorBoard support not enabled";
}

#endif // USE_TENSORBOARD

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
