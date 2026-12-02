//
// Created by b-boy on 02.12.2026.
//
module;

#include <string>
#include <memory>
#include <SDL3/SDL.h>
#include <ufox_engine_export.h>
#include <vulkan/vulkan_raii.hpp>

export module ufox_runtime_lib;

import ufox_key;

export namespace ufox::runtime {

struct ApplicationDataBase;

struct UFOX_ENGINE_EXPORT RunTimeContext {
  bool                  isRunning{};
  bool                  isRendering{};
  bool                  isStarted{};
  bool                  isResized{};
  double                deltaTime{};
  SDL_Event             event{};
  ApplicationDataBase*  appData{};
  vk::Extent2D          screenSize{};

  void reset() {
    isRunning = true;
    isStarted = false;
    isRendering = true;
    deltaTime = 0;
  }
};

struct UFOX_ENGINE_EXPORT ApplicationDataBase {
  ApplicationDataBase(const std::string_view engineTitle,const std::string_view engineVersion) : engineTitleID(engineTitle), engineVersionID(engineVersion) {}
  virtual ~ApplicationDataBase() = default;

  const KeyID                                                       engineTitleID{};
  const KeyID                                                       engineVersionID{};

  std::unique_ptr<RunTimeContext>                                   runtimeContext{};

  [[nodiscard]] std::string getEngineTitle() const noexcept {return  engineTitleID.data + " " + engineVersionID.data;}
};

}
