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
#include "SystraceMonitor.h"
#include <glog/logging.h>
#include <dlfcn.h>
#include "utils.h"

// 引入 SysTrace 动态库接口头文件

namespace dynolog_npu {
    namespace ipc_monitor {
// 定义函数指针类型
typedef int (*SysTraceStartFunc)();
typedef int (*SysTraceStopFunc)();

bool SystraceMonitor::CheckAndSetSavePath(const std::string &savePath) {
    if (savePath.empty()) {
        LOG(ERROR) << "SystraceMonitor CheckAndSetSavePath failed, path is empty";
        return false;
    }
    savePath_ = savePath;
    return true;
}

bool SystraceMonitor::Start(const std::string &savePath) {
    LOG(INFO) << "Enter Start /usr/local/lib/ ++++++++++";
    if (start_.load()) {
        LOG(WARNING) << "SystraceMonitor is running";
        return true;
    }

    if (!CheckAndSetSavePath(savePath)) {
        LOG(INFO) << "SysTrace started successfully, log saved to: ";
        return false;
    }

    // 动态加载库并调用函数
    void* handle = dlopen("/usr/local/lib/libsysTrace.so", RTLD_LAZY);
    if (!handle) {
        LOG(ERROR) << "Failed to load libsysTrace.so: " << dlerror();
        return false;
    }

    LOG(INFO) << "Before SYsTraceStart +++++++++++";
    SysTraceStartFunc SysTrace_Start = (SysTraceStartFunc)dlsym(handle, "start");
    if (!SysTrace_Start) {
        LOG(ERROR) << "Failed to find SysTrace_Start: " << dlerror();
        dlclose(handle);
        return false;
    }

    int ret = SysTrace_Start();
    dlclose(handle);

    LOG(INFO) << "After SYsTRaceStart +++++++++++";
    if (!ret) {
        LOG(ERROR) << "Failed to start SysTrace, ret code: " << ret;
        return false;
    }

    LOG(INFO) << "SysTrace started successfully, log saved to: " << savePath_;
    start_.store(true);
    return true;
}

bool SystraceMonitor::Stop() {
    if (!start_.load()) {
        LOG(WARNING) << "SystraceMonitor is not running";
        return true;
    }

    void* handle = dlopen("/usr/local/lib/libsysTrace.so", RTLD_LAZY);
    if (!handle) {
        LOG(ERROR) << "Failed to load libsysTrace.so: " << dlerror();
        return false;
    }

    SysTraceStopFunc SysTrace_Stop = (SysTraceStopFunc)dlsym(handle, "stop");
    if (!SysTrace_Stop) {
        LOG(ERROR) << "Failed to find SysTrace_Stop: " << dlerror();
        dlclose(handle);
        return false;
    }

    int ret = SysTrace_Stop();
    dlclose(handle);

    if (!ret) {
        LOG(ERROR) << "Failed to stop SysTrace, ret code: " << ret;
        return false;
    }

    LOG(INFO) << "SysTrace stopped successfully";
    start_.store(false);
    return true;
}

bool SystraceMonitor::IsStarted() {
    return start_.load();
}

    } // namespace ipc_monitor
} // namespace dynolog_npu