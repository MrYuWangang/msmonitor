# mindstudio_monitor模块说明

## IPCMonitor

提供IPC(Inter-Process Communication)通信接口以及独立控制mspti monitor采集和获取性能数据的能力
1. IPC控制通道: profiler backend向dynolog daemon获取profiler配置
2. IPC数据通道: mspti monitor向dynolog daemon发送性能数据
3. 轻量化性能数据采集
  * 控制mspti monitor启停采集数据
  * 在线获取mspti monitor采集的性能数据
  * 将mspti monitor采集的性能数据以excel格式导出到本地

## PyDynamicMonitorProxy接口说明

* `init_dyno` 向dynolog daemon发送注册请求
  * input: npu_id(int)
  * return: None
* `poll_dyno` 向dynolog daemon获取Profiler控制参数
  * input: None
  * return: str，返回控制参数
* `enable_dyno_npu_monitor` 开启mspti监控
  * input: cfg_map(Dict[str,str]) 参数配置
  * return: None
* `finalize_dyno` 释放msmonitor中相关资源、线程
  * input: None
  * return: None
* `update_profiler_status` 上报profiler_status
  * input: status(Dict[str,str])
  * return: None

## ActivityKind枚举类说明

该枚举类定义 mspti monitor 支持的数据采集类型，用于 monitor 模块的配置，每个枚举值对应 mspti monitor 的一种数据采集类型

  * ActivityKind.Marker: 采集 mstx 打点数据，返回 Marker 数据结构
  * ActivityKind.Kernel: 采集计算类算子的耗时数据，返回 Kernel 数据结构
  * ActivityKind.Communication: 采集通信类算子的耗时数据，返回 Communication 数据结构
  * ActivityKind.API: 采集算子调用 API 的耗时数据，返回 API 数据结构
  * ActivityKind.RuntimeAPI: 采集 Runtime 组件 API 的调用耗时数据，返回 API2 数据结构
  * ActivityKind.API2: 采集 ACL API 及算子调用 API 的耗时数据，返回 API2 数据结构

## Monitor接口说明

* `start` 开启 monitor 数据采集
  * input: kinds(List[ActivityKind]) 数据采集类型列表
  * return: None
* `stop` 停止 monitor 数据采集
  * input: None
  * return: None
* `get_result` 获取 monitor 采集的性能数据
  * input: None
  * return: Dict[ActivityKind, List[ActivityData]]，返回性能数据
* `save` 保存 monitor 采集的性能数据
  * input: file_path(str) 保存文件路径
  * return: None

## ActivityData数据结构说明

定义 Monitor 采集的性能数据结构

### Marker字段说明

* `name` (str): mstx打点消息名称
* `sourceKind` (str): 消息来源类型，"Host" 或 "Device"
* `domain` (str): 消息所属 domain 名称
* `id` (int): 消息ID
* `startNs` (int): 算子开始时间，单位：ns
* `endNs` (int): 算子结束时间，单位：ns
* `pid` (int): sourceKind 为 "Host" 时为进程ID，为 "Device" 时为 0
* `tid` (int): sourceKind 为 "Host" 时为线程ID，为 "Device" 时为 0
* `deviceId` (int): sourceKind 为 "Device" 时为marker所属设备ID，为 "Host" 时为 0
* `streamId` (int): sourceKind 为 "Device" 时为marker所属流ID，为 "Host" 时为 0

### Kernel字段说明

* `name` (str): 计算类算子名称
* `startNs` (int): 算子执行开始时间，单位：ns
* `endNs` (int): 算子执行结束时间，单位：ns
* `deviceId` (int): 算子执行所在的设备ID
* `streamId` (int): 算子执行所在的流ID
* `type` (str): 算子类型，例如 "KERNEL_AICORE"、"KERNEL_AIVEC"、"KERNEL_AICPU" 等

### Communication字段说明

* `name` (str): 通信类算子名称
* `startNs` (int): 算子执行开始时间，单位：ns
* `endNs` (int): 算子执行结束时间，单位：ns
* `deviceId` (int): 算子执行所在的设备ID
* `streamId` (int): 算子执行所在的流ID
* `count` (int): 算子传输的数据量
* `dataType` (str): 算子传输的数据类型，例如 "FP32"、"INT8" 等
* `commName` (str): 算子所属通信域名称
* `algType` (str): 算子所属通信算法类型，例如 "RING"、"MESH" 等

### API字段说明

* `name` (str): API 名称
* `startNs` (int): API 调用开始时间，单位：ns
* `endNs` (int): API 调用结束时间，单位：ns
* `pid` (int): 调用 API 的进程ID
* `tid` (int): 调用 API 的线程ID

### API2字段说明

* `name` (str): Runtime 组件 API 名称
* `startNs` (int): API 调用开始时间，单位：ns
* `endNs` (int): API 调用结束时间，单位：ns
* `pid` (int): 调用 API 的进程ID
* `tid` (int): 调用 API 的线程ID
* `level` (str): API 所属组件名称，例如 "runtime"、"acl" 等

## 安装方式

mindstudio_monitor模块安装请参见《[msMonitor工具安装指南](../docs/zh/install_guide.md)》。
