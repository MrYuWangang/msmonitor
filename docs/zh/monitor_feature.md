# Monitor

## 简介

Monitor 是集成在mindstudio_monitor中的一套接口，用户可以通过调用这些接口来开启、停止性能监控，以及获取监控数据。

## 使用前准备

安装msMonitor工具。详情请参见《[msMonitor工具安装指南](./install_guide.md)》，推荐使用下载软件包安装。

## Monitor功能介绍

**功能说明**

提供简单易用接口，采集计算类算子、通信类算子、API、Runtime API、Mstx等性能数据，用户可以根据需要选择采集的指标。

**接口说明**

参考mindstudio_monitor的[接口文档](../../plugin/README.md#monitor接口说明)。

**使用示例**

1. 在模型python脚本中引入Monitor接口。

   ```python
   from msmonitor import Monitor, ActivityKind
   ```

2. 在模型python脚本中调用Monitor接口启动性能监控。

   ```python
   # 开启性能监控
   monitor = Monitor()
   monitor.start(kinds=[
       ActivityKind.API,
       ActivityKind.Communication,
       ActivityKind.Kernel
   ])

   # 模型运行
   ......

   # 停止性能监控
   monitor.stop()
   ```

3. 在线获取性能数据。

   ```python
   # 获取性能数据并打印
   result = monitor.get_result()
   for kind, data in result.items():
       for item in data:
           print(f"kind: {kind}, name: {item.name}, durationNs: {item.startNs-item.endNs}")
   ```

4. 将性能数据写入本地文件，当前仅支持Excel格式。

   ```python
   # 将性能数据写入本地文件
   monitor.save("monitor_result.xlsx")
   ```

## 输出结果文件说明

落盘的Excel文件包含多个Sheet页，每个Sheet页对应一种采集的数据类型，例如API、Communication、Kernel等。

各个Sheet页的字段说明如下：

### Marker

* `name`: mstx打点消息内容
* `sourceKind`: 消息来源类型，"Host" 或 "Device"
* `domain`: 消息所属 domain 名称
* `id`: 消息ID
* `start(us)`: mstx打点开始时间，单位：us
* `end(us)`: mstx打点结束时间，单位：us
* `pid`: sourceKind 为 "Host" 时为进程ID，为 "Device" 时为 0
* `tid`: sourceKind 为 "Host" 时为线程ID，为 "Device" 时为 0
* `deviceId`: sourceKind 为 "Device" 时为marker所属设备ID，为 "Host" 时为 0
* `streamId`: sourceKind 为 "Device" 时为marker所属流ID，为 "Host" 时为 0
* `duration(us)`: mstx打点执行时间，单位：us

### Kernel

* `name`: 计算类算子名称
* `start(us)`: 算子执行开始时间，单位：us
* `end(us)`: 算子执行结束时间，单位：us
* `deviceId`: 算子执行所在的设备ID
* `streamId`: 算子执行所在的流ID
* `correlationId`: 算子执行关联ID，用于和API数据关联
* `type`: 算子类型，例如 "KERNEL_AICORE"、"KERNEL_AIVEC"、"KERNEL_AICPU" 等
* `duration(us)`: 算子执行时间，单位：us

### Communication

* `name`: 通信类算子名称
* `start(us)`: 算子执行开始时间，单位：us
* `end(us)`: 算子执行结束时间，单位：us
* `deviceId`: 算子执行所在的设备ID
* `streamId`: 算子执行所在的流ID
* `count`: 算子传输的数据量
* `dataType`: 算子传输的数据类型，例如 "FP32"、"INT8" 等
* `commName`: 算子所属通信域名称
* `algType`: 算子所属通信算法类型，例如 "RING"、"MESH" 等
* `correlationId`: 算子执行关联ID，用于和API数据关联
* `duration(us)`: 算子执行时间，单位：us

### API、AclAPI、NodeAPI、RuntimeAPI

* `name`: API 名称
* `start(us)`: API 调用开始时间，单位：us
* `end(us)`: API 调用结束时间，单位：us
* `pid`: 调用 API 的进程ID
* `tid`: 调用 API 的线程ID
* `correlationId`: API 调用关联ID，用于和Kernel/Communication数据关联
* `duration(us)`: API 调用时间，单位：us
