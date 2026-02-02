/*
 * Copyright (C) 2026-2026. Huawei Technologies Co., Ltd. All rights reserved.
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
#ifndef METRIC_API2_PROCESS_H
#define METRIC_API2_PROCESS_H

#include <vector>
#include <memory>
#include "MetricProcessBase.h"


namespace dynolog_npu {
namespace ipc_monitor {
namespace metric {

struct Api2Metric {
    uint64_t duration;
    uint64_t timestamp;
    uint32_t deviceId;
public:
    std::string seriesToJson();
};

class MetricApi2Process : public MetricProcessBase {
public:
    MetricApi2Process() = default;
    void ConsumeMsptiData(msptiActivity *record) override;
    std::vector<Api2Metric> AggregatedData();
    void SendProcessMessage() override;
    void Clear() override { records.clear(); };
private:
    std::mutex dataMutex;
    std::vector<std::shared_ptr<msptiActivityApi2>> records;
};
} // namespace metric
} // namespace ipc_monitor
} // namespace dynolog_npu

#endif // METRIC_API2_PROCESS_H
