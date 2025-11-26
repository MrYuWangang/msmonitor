// Copyright (c) Meta Platforms, Inc. and affiliates.

#include "gtest/gtest.h"
#include "dynolog_npu/dynolog/src/utils.h"

namespace dynolog {

class UtilsTest : public ::testing::Test {
 protected:
  void SetUp() override {
    // 设置测试环境
  }

  void TearDown() override {
    // 清理测试环境
  }
};

// 测试Rstrip函数
TEST_F(UtilsTest, RstripTest) {
  // 测试基本功能
  EXPECT_EQ(Rstrip("hello world   ", " "), "hello world");
  EXPECT_EQ(Rstrip("hello\nworld\n\n", "\n"), "hello\nworld");
  
  // 测试空字符串
  EXPECT_EQ(Rstrip("", " "), "");
  
  // 测试所有字符都被去除的情况
  EXPECT_EQ(Rstrip("   ", " "), "");
  
  // 测试没有匹配字符的情况
  EXPECT_EQ(Rstrip("hello", " "), "hello");
}

// 测试PathUtils::Access函数
TEST_F(UtilsTest, PathUtilsAccessTest) {
  // 测试当前目录是否可访问
  EXPECT_TRUE(PathUtils::Access(".", R_OK));
  
  // 测试不存在的路径
  EXPECT_FALSE(PathUtils::Access("/path/that/does/not/exist", R_OK));
  
  // 测试空路径
  EXPECT_FALSE(PathUtils::Access("", R_OK));
}

// 测试PathUtils::Exist函数
TEST_F(UtilsTest, PathUtilsExistTest) {
  // 测试当前目录是否存在
  EXPECT_TRUE(PathUtils::Exist("."));
  
  // 测试不存在的路径
  EXPECT_FALSE(PathUtils::Exist("/path/that/does/not/exist"));
  
  // 测试空路径
  EXPECT_FALSE(PathUtils::Exist(""));
}

// 测试PathUtils::IsFile函数
TEST_F(UtilsTest, PathUtilsIsFileTest) {
  // 测试当前文件是否为文件
  EXPECT_TRUE(PathUtils::IsFile(__FILE__));
  
  // 测试目录是否为文件
  EXPECT_FALSE(PathUtils::IsFile("."));
  
  // 测试不存在的路径
  EXPECT_FALSE(PathUtils::IsFile("/path/that/does/not/exist"));
  
  // 测试空路径
  EXPECT_FALSE(PathUtils::IsFile(""));
}

// 测试IsRoot函数
TEST_F(UtilsTest, IsRootTest) {
  // 测试当前用户是否为root
  // 这个测试在不同环境下结果可能不同，所以我们只测试函数是否能正常执行
  EXPECT_NO_THROW(IsRoot());
}

// 测试CheckJsonDepth函数
TEST_F(UtilsTest, CheckJsonDepthTest) {
  // 测试简单JSON
  EXPECT_TRUE(CheckJsonDepth("{\"key\": \"value\"}"));
  
  // 测试嵌套JSON
  EXPECT_TRUE(CheckJsonDepth("{\"level1\": {\"level2\": {\"level3\": \"value\"}}}"));
  
  // 测试数组JSON
  EXPECT_TRUE(CheckJsonDepth("[1, 2, 3, 4, 5]"));
  
  // 测试空JSON
  EXPECT_TRUE(CheckJsonDepth("{}"));
  EXPECT_TRUE(CheckJsonDepth("[]"));
}

// 测试GetCurrentUserHomePath函数
TEST_F(UtilsTest, GetCurrentUserHomePathTest) {
  // 测试获取当前用户家目录
  // 这个测试在不同环境下结果可能不同，所以我们只测试函数是否能正常执行
  std::string home_path = GetCurrentUserHomePath();
  EXPECT_NO_THROW(GetCurrentUserHomePath());
}

// 测试PathUtils::DirPathCheck函数
TEST_F(UtilsTest, PathUtilsDirPathCheckTest) {
  // 测试当前目录是否为有效目录路径
  EXPECT_TRUE(PathUtils::DirPathCheck("."));
  
  // 测试不存在的路径
  EXPECT_FALSE(PathUtils::DirPathCheck("/path/that/does/not/exist"));
  
  // 测试文件路径
  EXPECT_FALSE(PathUtils::DirPathCheck(__FILE__));
  
  // 测试空路径
  EXPECT_FALSE(PathUtils::DirPathCheck(""));
}

} // namespace dynolog

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
