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
#include <glog/logging.h>
#include <dlfcn.h>
#include "utils.h"
#include "SystraceMonitor.h"
namespace dynolog_npu {
namespace ipc_monitor {

bool SystraceMonitor::CheckAndSetSavePath(const std::string &savePath)
{
    if (savePath.empty()) {
        LOG(ERROR) << "SystraceMonitor CheckAndSetSavePath failed, path is empty";
        return false;
    }
    savePath_ = savePath;
    return true;
}
bool SystraceMonitor::Start(const std::string &savePath)
{
    if (start_.load()) {
        LOG(WARNING) << "SystraceMonitor is running";
        return true;
    }

    if (!CheckAndSetSavePath(savePath)) {
        LOG(ERROR) << "SystraceMonitor CheckAndSetSavePath failed";
        return false;
    }

    if (!lib_handle_) {
        lib_handle_ = dlopen("/usr/local/lib/libsysTrace.so", RTLD_LAZY);
        if (!lib_handle_) {
            LOG(ERROR) << "Failed to load libsysTrace.so: " << dlerror();
            return false;
        }

        start_func_ = reinterpret_cast<SysTraceStartFunc>(dlsym(lib_handle_, "start"));
        if (!start_func_) {
            LOG(ERROR) << "Failed to find SysTrace_Start: " << dlerror();
            dlclose(lib_handle_);
            lib_handle_ = nullptr;
            return false;
        }

        stop_func_ = reinterpret_cast<SysTraceStopFunc>(dlsym(lib_handle_, "stop"));
        if (!stop_func_) {
            LOG(ERROR) << "Failed to find SysTrace_Stop: " << dlerror();
            dlclose(lib_handle_);
            lib_handle_ = nullptr;
            start_func_ = nullptr;
            return false;
        }
    }

    bool ret = start_func_();
    if (!ret) {
        LOG(ERROR) << "Failed to start SysTrace, ret code: " << ret;
        return false;
    }

    LOG(INFO) << "SysTrace started successfully, log saved to: " << savePath_;
    start_.store(true);
    return true;
}
bool SystraceMonitor::Stop()
{
    if (!start_.load()) {
        LOG(WARNING) << "SystraceMonitor is not running";
        return true;
    }

    if (!lib_handle_ || !stop_func_) {
        LOG(ERROR) << "SysTrace library not loaded or stop function not found";
        start_.store(false);
        return false;
    }

    bool ret = stop_func_();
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