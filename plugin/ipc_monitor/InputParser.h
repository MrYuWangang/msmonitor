/*
 * Copyright (C) 2025-2025. Huawei Technologies Co., Ltd. All rights reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#ifndef INPUT_PARSER_H
#define INPUT_PARSER_H

#include <unordered_map>
#include <string>
#include <set>
#include "mspti.h"
#include "singleton.h"

namespace dynolog_npu {
namespace ipc_monitor {

struct MsptiMonitorCfg {
    std::set<msptiActivityKind> enableActivities;
    uint32_t reportIntervals;
    bool monitorStart;
    bool monitorStop;
    bool isMonitor;
    std::string savePath;
    std::string export_type;
};

// 新增 SysTrace 配置结构体
struct SysTraceCfg {
    bool traceStart;       // SysTrace 启动开关
    bool traceStop;        // SysTrace 停止开关
    bool isTracing;        // SysTrace 运行状态标识
    std::string savePath;  // 日志保存路径
    std::set<std::string> eventTypes;  // 事件类型集合
    std::string frameworkListPath;      // 关键事件采集函数路径
    std::set<uint32_t> cpuList;         // CPU核心集合
};

class InputParser : public Singleton<InputParser> {
public:
    MsptiMonitorCfg DynoLogGetOpts(std::unordered_map<std::string, std::string>& cmd);
    // 新增 SysTrace 参数解析方法
    SysTraceCfg DynoLogGetSysTraceOpts(std::unordered_map<std::string, std::string>& cmd);
};

} // namespace ipc_monitor
} // namespace dynolog_npu
#endif // INPUT_PARSER_H