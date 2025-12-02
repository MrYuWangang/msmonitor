# 项目目录

项目全量目录层级介绍如下：

```
├── docs                                                     # 项目文档目录
│   └── zh                                                   # 中文文档目录
│       ├── dir_structure.md                                 # 项目目录结构说明
│       ├── dyno_instruct.md                                 # dyno客户端使用说明
│       ├── dynolog_instruct.md                              # dynolog服务端使用说明
│       ├── faq.md                                           # 常见问题解答
│       ├── figures                                          # 文档图片资源目录
│       ├── install_guide.md                                 # 安装指南
│       ├── mindspore_adapter_instruct.md                    # MindSpore适配器使用说明
│       ├── mindstudio_vulnerability_handling_procedure.md   # 漏洞处理流程
│       ├── npumonitor_instruct.md                           # npu-monitor功能使用说明
│       ├── nputrace_instruct.md                             # nputrace功能使用说明
│       ├── public_ip_address.md                             # 公网地址说明
│       ├── release_notes.md                                 # 版本发布说明
│       └── security_statement.md                            # 安全声明
├── dynolog_npu                                              # dynolog_npu模块代码目录
│   ├── CMakeLists.txt                                       # CMake构建配置文件
│   ├── cli                                                  # dyno客户端源代码目录
│   │   ├── Cargo.toml                                       # Rust项目配置文件
│   │   └── src                                              # Rust项目源代码
│   ├── cmake                                                # CMake相关配置文件
│   │   ├── Findopenssl.cmake                                # OpenSSL查找配置
│   │   ├── config.ini                                       # 配置文件
│   │   └── download_opensource.sh                           # 开源组件下载脚本
│   ├── dynolog                                              # dynolog服务端源代码目录
│   │   └── src                                              # C++源代码
│   └── scripts                                              # RPM打包脚本
│       └── rpm                                              # RPM打包相关文件
├── plugin                                                   # 插件模块代码目录
│   ├── CMakeLists.txt                                       # CMake构建配置文件
│   ├── IPCMonitor                                           # IPC监控Python模块
│   ├── README.md                                            # 插件模块说明文档
│   ├── bindings.cpp                                         # Python绑定代码
│   ├── build.sh                                             # 插件构建脚本
│   ├── cmake                                                # CMake相关配置文件
│   ├── ipc_monitor                                          # IPC监控核心代码
│   ├── setup.py                                             # Python包安装脚本
│   ├── stub                                                 # 桩代码目录
│   └── third_party                                          # 第三方依赖
├── scripts                                                  # 构建、测试等脚本目录
│   ├── apply_dyno_patches.sh                                # dyno补丁应用脚本
│   ├── build.sh                                             # 主构建脚本
│   ├── gen_dyno_patches.sh                                  # dyno补丁生成脚本
│   └── run_tests.sh                                         # 测试运行脚本
├── test                                                     # 测试代码目录
│   ├── st                                                   # 系统测试用例目录
│   └── ut                                                   # 单元测试用例目录
├── third_party                                              # 第三方依赖库
│   └── dynolog                                              # dynolog第三方依赖
├── .gitignore                                               # Git忽略文件配置
├── .gitmodules                                              # Git子模块配置
├── LICENSE                                                  # 项目许可证
├── Third_Party_Open_Source_Software_Notice                  # 第三方开源软件声明
└── README.md                                                # 项目说明文档
```
