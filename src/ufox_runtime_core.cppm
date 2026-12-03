//
// Created by b-boy on 02.12.2026.
//
module;

#include <string>
#include <ufox_engine_export.h>
#include <vulkan/vulkan_raii.hpp>

export module ufox_runtime_core;

import ufox_key;
import ufox_nanoid;
import ufox_runtime_lib;
import ufox_windowing;
import  ufox_gpu_lib;

export  namespace ufox::runtime {
void UFOX_ENGINE_EXPORT MakeApplicationData(std::unique_ptr<ApplicationDataBase>& appData ,std::string_view engineTitle,std::string_view engineVersion, const vk::Extent2D screenSize) {
    appData = std::make_unique<ApplicationDataBase>(engineTitle, engineVersion);
    appData->runtimeContext = std::make_unique<RunTimeContext>();
    appData->runtimeContext->appData    = appData.get();
    appData->runtimeContext->screenSize = screenSize;
    appData->runtimeContext->reset();
}

void UFOX_ENGINE_EXPORT SetApplicationDataGPUResource(const std::unique_ptr<ApplicationDataBase>& appData ,gpu::GPUResources& gpu) {
    appData->gpu = &gpu;
}

class UFOX_ENGINE_EXPORT LogicLoop {
    public:
    LogicLoop() = default;
    ~LogicLoop() = default;

    void invoke() {

    }

    private:
    std::unique_ptr<ApplicationDataBase> appData;
};
}