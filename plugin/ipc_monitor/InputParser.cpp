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
#include "InputParser.h"
#include <unordered_set>
#include <unordered_map>
#include <functional>
#include <limits>
#include <climits>
#include <algorithm>
#include <glog/logging.h>
#include "utils.h"

namespace dynolog_npu {
namespace ipc_monitor {
namespace {

const std::string MSPTI_ACTIVITY_KIND_KEY = "MSPTI_ACTIVITY_KIND";
const std::string REPORT_INTERVAL_S_KEY = "REPORT_INTERVAL_S";
const std::string NPU_MONITOR_START_KEY = "NPU_MONITOR_START";
const std::string NPU_MONITOR_STOP_KEY = "NPU_MONITOR_STOP";
const std::string NPU_MONITOR_SAVE_PATH = "NPU_MONITOR_LOG_FILE";
const std::string NPU_MONITOR_EXPORT_TYPE = "NPU_MONITOR_EXPORT_TYPE";

// 新增 SysTrace 专属参数键名
const std::string SYSTRACE_START_KEY = "SYSTRACE_START";
const std::string SYSTRACE_STOP_KEY = "SYSTRACE_STOP";
const std::string SYSTRACE_SAVE_PATH = "SYSTRACE_LOG_FILE";
const std::string SYSTRACE_EVENT_TYPE = "EVENT_TYPE";
const std::string SYSTRACE_FRAMEWORK_LIST_PATH = "FRAMEWORK_LIST_PATH";
const std::string SYSTRACE_CPU_LIST = "CPU_LIST";

// 新增 定义 SYSTRACE_EVENT_TYPE 允许的合法值
const std::unordered_set <std::string> validEventTypes = {
        "Framework",
        "CPU",
        "MEM",
        "LOCK",
};

const std::unordered_map<std::string, msptiActivityKind> kindStrMap = {
    {"Marker", MSPTI_ACTIVITY_KIND_MARKER},
    {"Kernel", MSPTI_ACTIVITY_KIND_KERNEL},
    {"API", MSPTI_ACTIVITY_KIND_API},
    {"Hccl", MSPTI_ACTIVITY_KIND_HCCL},
    {"Memory", MSPTI_ACTIVITY_KIND_MEMORY},
    {"MemSet", MSPTI_ACTIVITY_KIND_MEMSET},
    {"MemCpy", MSPTI_ACTIVITY_KIND_MEMCPY},
    {"Communication", MSPTI_ACTIVITY_KIND_COMMUNICATION}
};

bool isValidKind(const std::string& kindStrs)
{
    auto kindStrList = split(kindStrs, ',');
    return std::all_of(kindStrList.begin(), kindStrList.end(), [&kindStrMap](const std::string& kindStr) {
        return kindStrMap.find(kindStr) != kindStrMap.end();
    });
}

bool isValidExportType(const std::string& s)
{
    std::string lowerS = s;
    std::transform(lowerS.begin(), lowerS.end(), lowerS.begin(), ::tolower);
    return lowerS == "db" || lowerS == "jsonl";
}

bool isUint32(const std::string& s)
{
    if (s.empty() || s.find_first_not_of("0123456789") != std::string::npos) {
        return false;
    }
    try {
        unsigned long long value = std::stoull(s);
        return value <= std::numeric_limits<uint32_t>::max();
    } catch (...) {
        return false;
    }
}

bool isBool(const std::string& s)
{
    std::string lowerS = s;
    std::transform(lowerS.begin(), lowerS.end(), lowerS.begin(), ::tolower);
    return lowerS == "true" || lowerS == "false";
}

bool isValidPath(const std::string& s)
{
    return s.length() <= PATH_MAX;
}

struct Rule {
    bool required = true;
    std::function<bool(const std::string&)> validate;
    std::string description;
};

std::unordered_map<std::string, Rule> rules = {
    {MSPTI_ACTIVITY_KIND_KEY, {true, isValidKind,
        "valid values: Marker, Kernel, API, Hccl, Memory, MemSet, MemCpy, Communication"}},
    {REPORT_INTERVAL_S_KEY, {true, isUint32, "valid values: uint32"}},
    {NPU_MONITOR_START_KEY, {true, isBool, "valid values: true/True, false/False"}},
    {NPU_MONITOR_STOP_KEY, {true, isBool, "valid values: true/True, false/False"}},
    {NPU_MONITOR_SAVE_PATH, {true, isValidPath, "valid path (max length 4096 characters)"}},
    {NPU_MONITOR_EXPORT_TYPE, {true, isValidExportType, "valid values: DB/Jsonl"}},
};

// 新增：校验 EVENT_TYPE（支持逗号分隔的多个事件类型，如"sched,irq"）
bool isValidEventType(const std::string &s) {
    if (s.empty()) return true;
    auto types = split(s, ',');
    return std::all_of(types.begin(), types.end(), [](const std::string &type) {
        return validEventTypes.count(type) > 0;
    });
}

// 新增：校验 CPU_LIST（格式为逗号分隔的正整数，如"0,1,2"）
bool isValidCpuList(const std::string &s) {
    if (s.empty()) return true;
    auto cpus = split(s, ',');
    return std::all_of(cpus.begin(), cpus.end(), [](const std::string &cpu) {
        return isUint32(cpu);
    });
}

// 新增 SysTrace 参数校验规则
const std::unordered_map <std::string, Rule> sysTraceRules = {
        {SYSTRACE_START_KEY,           {true,  isBool,      "valid values: true/True, false/False (systrace start switch)"}},
        {SYSTRACE_STOP_KEY,            {true,  isBool,      "valid values: true/True, false/False (systrace stop switch)"}},
        {SYSTRACE_SAVE_PATH,           {true,  isValidPath, "valid path for systrace output (max length 4096 characters)"}},
        {SYSTRACE_EVENT_TYPE,          {false, isValidEventType,
                                                            "valid values: Framework, CPU, MEM, LOCK"}},
        {SYSTRACE_FRAMEWORK_LIST_PATH, {false, isValidPath,
                                                            "valid path for framework list (max length 4096 characters, optional)"}},
        {SYSTRACE_CPU_LIST,            {false, isValidCpuList,
                                                            "valid CPU cores (comma-separated uint32, e.g., \"0,1,2\")"}}
};

// 新增：将字符串转换为CPU核心集合（如"0,1,2" -> {0,1,2}）
std::set <uint32_t> str2CpuList(const std::string &cpuStr) {
    std::set <uint32_t> cpus;
    if (cpuStr.empty()) return cpus;
    auto cpuStrList = split(cpuStr, ',');
    for (const auto &s: cpuStrList) {
        uint32_t cpu;
        Str2Uint32(cpu, s);
        cpus.insert(cpu);
    }
    return cpus;
}

// 新增：将字符串转换为事件类型集合（如"Framework,CPU" -> {"Framework", "CPU"}）
std::set <std::string> str2EventTypes(const std::string &eventStr) {
    std::set <std::string> events;
    if (eventStr.empty()) return events;
    auto eventList = split(eventStr, ',');
    for (const auto &e: eventList) {
        events.insert(e);
    }
    return events;
}

bool validateArgs(const std::unordered_map<std::string, std::string>& args,
                  const std::unordered_map<std::string, Rule>& rules)
{
    for (const auto& rulePair : rules) {
        const std::string& key = rulePair.first;
        const Rule& rule = rulePair.second;
        auto it = args.find(key);
        if (it == args.end()) {
            if (rule.required) {
                LOG(ERROR) << "Missing required key: " << key << "\n";
                continue;
            }
        }
        if (!rule.validate(it->second)) {
            LOG(ERROR) << "Invalid value for " << key
                      << " = '" << it->second
                      << "' (" << rule.description << ")\n";
            return false;
        }
    }
    return true;
}

std::set<msptiActivityKind> str2Kinds(const std::string& kindStrs)
{
    std::set<msptiActivityKind> res;
    auto kindStrList = split(kindStrs, ',');
    for (auto& kindStr : kindStrList) {
        auto kind = kindStrMap.find(kindStr);
        if (kind == kindStrMap.end()) {
            return {MSPTI_ACTIVITY_KIND_INVALID};
        }
        res.insert(kind->second);
    }
    return res;
}
}

MsptiMonitorCfg InputParser::DynoLogGetOpts(std::unordered_map<std::string, std::string>& cmd)
{
    if (!validateArgs(cmd, rules)) {
        return {{MSPTI_ACTIVITY_KIND_INVALID}, 0, false, false, false, "", ""};
    }
    auto activityKinds = str2Kinds(cmd[MSPTI_ACTIVITY_KIND_KEY]);
    uint32_t reportTimes = 0;
    Str2Uint32(reportTimes, cmd[REPORT_INTERVAL_S_KEY]);
    bool startSwitch = false; 
    Str2Bool(startSwitch, cmd[NPU_MONITOR_START_KEY]);
    bool endSwitch = false;
    Str2Bool(endSwitch, cmd[NPU_MONITOR_STOP_KEY]);
    return {activityKinds, reportTimes, startSwitch, endSwitch, true, cmd[NPU_MONITOR_SAVE_PATH], cmd[NPU_MONITOR_EXPORT_TYPE]};
}

// 新增 SysTrace 参数解析实现
SysTraceCfg InputParser::DynoLogGetSysTraceOpts(std::unordered_map <std::string, std::string> &cmd) {
    // 校验 SysTrace 输入参数）
    if (!validateArgs(cmd, sysTraceRules)) {
        return {false, false, false, "", {}, "", {}}; // 校验失败返回默认无效配置
    }

    // 解析启动/停止开关
    bool traceStart = false;
    Str2Bool(traceStart, cmd[SYSTRACE_START_KEY]);
    bool traceStop = false;
    Str2Bool(traceStop, cmd[SYSTRACE_STOP_KEY]);

    // 初始化运行状态：根据开关逻辑设置初始状态
    bool isTracing = false;
    if (traceStart && !traceStop) {
        isTracing = true; // 启动开关打开且停止开关关闭时，初始状态为运行中
    }

    // 解析新增参数
    std::string eventTypeStr = cmd.count(SYSTRACE_EVENT_TYPE) ? cmd[SYSTRACE_EVENT_TYPE] : "";
    std::set <std::string> eventTypes = str2EventTypes(eventTypeStr);

    std::string frameworkPath = cmd.count(SYSTRACE_FRAMEWORK_LIST_PATH) ? cmd[SYSTRACE_FRAMEWORK_LIST_PATH]
                                                                        : "";

    std::string cpuListStr = cmd.count(SYSTRACE_CPU_LIST) ? cmd[SYSTRACE_CPU_LIST] : "";
    std::set <uint32_t> cpuList = str2CpuList(cpuListStr);

    // 返回包含新增参数的配置
    return {
            traceStart,
            traceStop,
            isTracing,
            cmd[SYSTRACE_SAVE_PATH],
            eventTypes,
            frameworkPath,
            cpuList
    };
}

} // namespace ipc_monitor
} // namespace dynolog_npu