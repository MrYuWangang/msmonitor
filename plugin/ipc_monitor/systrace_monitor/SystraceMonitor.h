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
#ifndef SYSTRACE_MONITOR_H
#define SYSTRACE_MONITOR_H
#include <atomic>
#include "singleton.h"
#include <string>

namespace dynolog_npu {
    namespace ipc_monitor {

        class SystraceMonitor : public Singleton<SystraceMonitor> {
            friend class Singleton<SystraceMonitor>;

        public:
            // 启动 SysTrace，参数为日志保存路径
            bool Start(const std::string& savePath);
            // 停止 SysTrace
            bool Stop();
            // 检查是否正在运行
            bool IsStarted();
            // 检查并设置日志保存路径（合法性校验）
            bool CheckAndSetSavePath(const std::string& savePath);

        private:
            SystraceMonitor() = default;
            ~SystraceMonitor() = default;
            std::atomic<bool> start_{false};
            std::string savePath_;  // 日志保存路径
        };

    } // namespace ipc_monitor
} // namespace dynolog_npu

#endif // SYSTRACE_MONITOR_H