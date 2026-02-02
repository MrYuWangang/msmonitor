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
   from IPCMonitor import Monitor, ActivityKind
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
