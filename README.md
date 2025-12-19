# MindStudio-Monitor

## 📌 简介
MindStudio-Monitor（msmonitor）是MindStudio推出的一站式在线监控工具，提供用户在集群场景性能监控定位端到端能力。msMonitor基于[dynolog](https://github.com/facebookincubator/dynolog)开发，结合AI框架（[Ascend PyTorch Profiler](https://www.hiascend.com/document/detail/zh/mindstudio/81RC1/T&ITools/Profiling/atlasprofiling_16_0090.html#ZH-CN_TOPIC_0000002353635602__zh-cn_topic_0000002370275077_section17272160135118)、[MindSpore Profiler](https://www.hiascend.com/document/detail/zh/mindstudio/81RC1/T&ITools/Profiling/atlasprofiling_16_0087.html#ZH-CN_TOPIC_0000002353475766__zh-cn_topic_0000002370195177_section0157845102716)）的动态采集能力和[MSPTI](https://www.hiascend.com/document/detail/zh/mindstudio/81RC1/T&ITools/Profiling/atlasprofiling_16_0021.html)，为用户提供**nputrace**和**npu-monitor**功能：
1. **npu-monitor功能**：轻量常驻后台，监控关键算子耗时
2. **nputrace功能**：获取到框架、CANN以及device的详细性能数据

![msMonitor](./docs/zh/figures/msMonitor.png)  

如上图所示msMonitor分为三部分： 
1. **Dynolog daemon**：dynolog守护进程，每个节点只有一个守护进程，负责接收dyno CLI的RPC请求、触发nputrace和npu-monitor功能、上报数据的处理以及最终数据的展示，dynolog的详细介绍请参见[dynolog](./docs/zh/dynolog_instruct.md)。
2. **Dyno CLI**：dyno客户端，为用户提供nputrace和npu-monitor子命令，任意节点都可以安装，dyno的详细介绍请参见[dyno](./docs/zh/dyno_instruct.md)。
3. **MSPTI Monitor**：基于MSPTI实现的监控子模块，通过调用MSPTI的API获取性能数据，并上报给Dynolog daemon。

## 📂 目录结构
关键目录如下，详细目录介绍参见[项目目录](./docs/zh/dir_structure.md)。

```
├── docs                    # 项目文档目录
│   └── zh                  # 中文文档目录
├── dynolog_npu             # dynolog_npu模块代码目录
├── plugin                  # 插件模块代码目录
├── scripts                 # 构建、测试等脚本目录
│   ├── build.sh            # dynolog_npu构建脚本
│   ├── run_st.sh           # 系统测试脚本
│   └── run_ut.sh           # 单元测试脚本
├── test                    # 测试代码目录
│   ├── st                  # 系统测试用例
│   └── ut                  # 单元测试用例
├── third_party             # 第三方依赖库
└── README.md               # 项目说明文档
```

## 💻 版本说明
msMonitor由三个文件组成，其中dyno和dynolog可以被打包为deb包或者rpm包。最新的预编译安装包和版本依赖请参见《[版本说明](./docs/zh/release_notes.md)》。目前msMonitor支持在[PyTorch](https://gitcode.com/Ascend/pytorch)框架和[MindSpore](https://www.mindspore.cn/)框架上运行。 

| 文件名                                                                                                  | 用途                                                                                                                | 
|------------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------|
| dyno                                                                                                 | dyno客户端二进制文件                                                                                                      |
| dynolog                                                                                              | dynolog服务端二进制文件                                                                                                   |
| msmonitor_plugin-{mindstudio_version}-cp{python_version}-cp{python_version}-linux_{system_architecture}.whl | MSPTI Monitor、IPC等公共能力工具包，{mindstudio_version}表示mindstudio版本号，{python_version}表示python版本号，{system_architecture}表示CPU架构系统 |

## 🔧 环境部署
安装msMonitor工具。详情请参见《[msMonitor安装指南](./docs/zh/install_guide.md)》，推荐使用下载软件包安装。

## 🚀 快速入门
npu-monitor和nputrace功能详细说明请参见[特性介绍](#📖-特性介绍)章节，下面介绍msMonitor常见的使用场景：
1. 先使用npu-monitor功能获取关键算子耗时。
2. 当发现监控到关键算子耗时劣化，使用nputrace功能采集详细性能数据做分析。

**操作步骤**
1. 拉起dynolog daemon进程

- 示例
```bash
# 命令行方式开启dynolog daemon
dynolog --enable-ipc-monitor --certs-dir /home/server_certs

# 如需使用Tensorboard展示数据，传入参数--metric_log_dir用于指定Tensorboard文件落盘路径
# 示例：
dynolog --enable-ipc-monitor --certs-dir /home/server_certs --metric_log_dir /tmp/metric_log_dir # dynolog daemon的日志路径为：/var/log/dynolog.log
```

2. 使能msMonitor环境变量
```bash
export MSMONITOR_USE_DAEMON=1
```

3. 设置LD_PRELOAD使能MSPTI（使能npu-monitor功能设置）
```bash
# 默认路径示例：export LD_PRELOAD=/usr/local/Ascend/ascend-toolkit/latest/lib64/libmspti.so
export LD_PRELOAD=<CANN toolkit安装路径>/ascend-toolkit/latest/lib64/libmspti.so
```
4. 拉起训练/推理任务
```bash
bash run_ai_task.sh
```
5. 使用dyno命令行触发npu-monitor监控关键算子耗时
```bash
# 开启npu-monitor，上报周期30s, 上报数据类型为Kernel
dyno --certs-dir /home/client_certs npu-monitor --npu-monitor-start --report-interval-s 30 --mspti-activity-kind Kernel
```
```bash
# 关闭npu-monitor
dyno --certs-dir /home/client_certs npu-monitor --npu-monitor-stop
```
6. 使用dyno命令行触发nputrace采集详细trace数据（需要关闭npu-monitor功能才能触发nputrace功能）
```bash
# 从第10个step开始采集，采集2个step，采集框架、CANN和device数据，同时采集完后自动解析以及解析完成不做数据精简，落盘路径为/tmp/profile_data
dyno --certs-dir /home/client_certs nputrace --start-step 10 --iterations 2 --activities CPU,NPU --analyse --data-simplification false --log-file /tmp/profile_data
```

## 📖 特性介绍
⚠️ 由于底层资源限制，npu-monitor功能和nputrace不能同时开启。

1. 执行 nputrace或者npu-monitor 命令后，响应结果里有一个 ‘response’ 的json字符串。该字符串中的 ‘commandStatus’ 字段用于标识命令是否生效：‘effective’ 表示命令会生效，‘ineffective’ 表示命令无效。其他字段均为 dynolog 的原生字段（仅状态为‘effective’时存在）。

### 🟢 status状态查询
```
dyno --certs-dir <CERT_DIR> status  # dyno和dynolog中--certs-dir传入参数值须保持一致；<CERT_DIR>可传入证书路径，如果不使用TLS证书密钥，设置为NO_CERTS。
```
输入以上命令后，会打印一个json字符串，例如：{"current_step":1,"npumonitor":"Idle","nputrace":"Ready","start_step":5,"stop_step":10}。

**状态说明：**
- Uninitialized：程序未启动或者dynolog init之前。
- Idle：没有下发命令。
- Ready：命令已下发，暂未到达指定step。
- Running：正在采集数据。

**其他说明：**
- nputrace字段有Uninitialized、Idle、Running、Ready四种状态，npumonitor字段有Uninitialized、Idle、Running三种状态。
- start_step、stop_step表示采集step的范围。PyTorch框架下有效采集范围为[start_step, stop_step)，即包含start_step，但不包含stop_step。MindSpore框架下有效采集范围为[start_step, stop_step]，包含stop_step。
- nputrace为Running或者Ready状态时，才会打印start_step和stop_step。
- current_step默认值为-1。
- MindSpore框架下nputrace没有Ready状态。

### 📈 npu-monitor特性
npu-monitor特性为用户提供轻量化监控关键指标的能力，npu-monitor基于[MSPTI](https://www.hiascend.com/document/detail/zh/mindstudio/81RC1/T&ITools/Profiling/atlasprofiling_16_0021.html)开发，用户可以通过npu-monitor查看模型运行时的计算、通信算子执行耗时。
具体使用方式请参见[npu-monitor](./docs/zh/npumonitor_instruct.md)，MindSpore框架下使用方式请参见[MindSpore框架下msMonitor的使用方法](./docs/zh/mindspore_adapter_instruct.md)。

### 📊 nputrace特性
nputrace特性为用户提供动态触发AI框架（[Ascend PyTorch Profiler](https://www.hiascend.com/document/detail/zh/mindstudio/81RC1/T&ITools/Profiling/atlasprofiling_16_0090.html)、[MindSpore Profiler](https://www.hiascend.com/document/detail/zh/mindstudio/81RC1/T&ITools/Profiling/atlasprofiling_16_0087.html)）采集解析的能力，即实现模型拉起后不需要中断模型运行，可多次触发不同配置Profiler采集解析。采集的性能数据可以使用[MindStudio Insight](https://www.hiascend.com/document/detail/zh/mindstudio/81RC1/GUI_baseddevelopmenttool/msascendinsightug/Insight_userguide_0002.html)进行可视化，效果图如下。
具体使用方式请参见[nputrace](./docs/zh/nputrace_instruct.md)，MindSpore框架下使用方式请参见[MindSpore框架下msMonitor的使用方法](./docs/zh/mindspore_adapter_instruct.md)。
![MindStudio Insight TimeLine可视化效果图](./docs/zh/figures/mindstudio_insight.png)

## ❓ FAQ
[msMonitor FAQ](./docs/zh/faq.md)

## 🔒 安全声明
MindStudio-Monitor产品的安全加固信息、公网地址信息等内容。详情请参见《[安全声明](./docs/zh/security_statement.md)》。

## 🔑 License
MindStudio-Monitor产品许可证。详见[LICENSE](./LICENSE)文件。

## 贡献声明
1. 提交错误报告：如果您在msprof-analyze中发现了一个不存在安全问题的漏洞，请在msprof-analyze仓库中的Issues中搜索，以防该漏洞已被提交，如果找不到漏洞可以创建一个新的Issues。如果发现了一个安全问题请不要将其公开，请参阅安全问题处理方式。提交错误报告时应该包含完整信息。
2. 安全问题处理：本项目中对安全问题处理的形式，请通过邮箱通知项目核心人员确认编辑.
3. 解决现有问题：通过查看仓库的Issues列表可以发现需要处理的问题信息, 可以尝试解决其中的某个问题
4. 如何提出新功能：请使用Issues的Feature标签进行标记，我们会定期处理和确认开发。
5. 开始贡献：   
   a. Fork本项目的仓库。  
   b. Clone到本地。  
   c. 创建开发分支。  
   d. 本地自测，提交前请通过所有的已经单元测试，以及为您要解决的问题新增单元测试。  
   e. 提交代码。  
   f. 新建Pull Request。  
   g. 代码检视，您需要根据评审意见修改代码，并再次推送更新。此过程可能会有多轮。  
   h. 当您的PR获得足够数量的检视者批准后，Committer会进行最终审核。  
   i. 审核和测试通过后，CI会将您的PR合并入到项目的主干分支。  
