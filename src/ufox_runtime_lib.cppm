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
import ufox_gpu_lib;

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

  void setScreenSize(const vk::Extent2D& size) {
    screenSize = size;
  }
};

struct UFOX_ENGINE_EXPORT ApplicationDataBase {
  explicit ApplicationDataBase(const std::string_view engineTitle,const std::string_view engineVersion) : engineTitleID(engineTitle), engineVersionID(engineVersion) {}
  virtual ~ApplicationDataBase()=default;

  const KeyID                                                       engineTitleID{};
  const KeyID                                                       engineVersionID{};

  std::unique_ptr<RunTimeContext>                                   runtimeContext{};
  gpu::GPUResources*                                                gpu{nullptr};
};

struct UFOX_ENGINE_EXPORT EventSystemBase {

    explicit EventSystemBase(const std::string_view id_, const ApplicationDataBase& appData_ ) : appData(appData_), id(id_) {}

    virtual ~EventSystemBase() = default;
    const ApplicationDataBase& appData;

    // ── public non-virtual interface ──────────────────────────────────────
    void executeAppStarted() {
        onAppStarted();
    }

    void executeAppRun() {
        onAppRun();
    }

    void executeAppClose() {
        onAppClose();
    }

    void executeStart() {
        onStart(*appData.runtimeContext);
    }

    void executeUpdate() {
        onUpdate(*appData.runtimeContext);
    }

    void executeLateUpdate() {
        onLateUpdate(*appData.runtimeContext);
    }

    void executeFixedUpdate() {
        onFixedUpdate(*appData.runtimeContext);
    }

    void executeEvents() {
        onEvents(*appData.runtimeContext);
    }

    void executeRenderPass(const vk::raii::CommandBuffer& cmb,const uint32_t& imageIndex,
            const vk::RenderingAttachmentInfo& colorAttachment, const vk::RenderingAttachmentInfo& stencilAttachment) {
        onRenderPass(cmb,imageIndex, *appData.runtimeContext,colorAttachment,stencilAttachment);
    }

    void executeReconstructBuffers() {
        onReconstructBuffers();
    }

    void executeUpdateBuffers(const uint32_t imageIndex) {
        onUpdateBuffers(imageIndex);
    }


    void executeWinResize(const vk::Extent2D& size) {
        onWinResize(size);
    }

    void executeWinFocusGained() {
        onWinFocusGained();
    }

    void executeWinFocusLost() {
        onWinFocusLost();
    }

    void executeWinClose() {
        onWinClose();
    }


    [[nodiscard]] const KeyID* getId() const noexcept { return &id; }

protected:
    const KeyID id{};

private:
    // ── hooks — override only what you need (empty defaults) ──────────────
    virtual void onAppStarted() {}
    virtual void onAppRun() {}
    virtual void onAppClose() {}

    virtual void onStart(const RunTimeContext& ctx) {}
    virtual void onUpdate(const RunTimeContext& ctx) {}
    virtual void onLateUpdate(const RunTimeContext& ctx) {}
    virtual void onFixedUpdate(const RunTimeContext& ctx) {}
    virtual void onEvents(const RunTimeContext& ctx) {}

    virtual void onRenderPass(const vk::raii::CommandBuffer& cmb,const uint32_t& imageIndex, const RunTimeContext& ctx,
            const vk::RenderingAttachmentInfo& colorAttachment, const vk::RenderingAttachmentInfo& stencilAttachment) {}
    virtual void onReconstructBuffers() {}
    virtual void onUpdateBuffers(uint32_t /*imageIndex*/) {}
    virtual void onWinResize(const vk::Extent2D& size) {}
    virtual void onWinFocusGained() {}
    virtual void onWinFocusLost() {}
    virtual void onWinClose() {}
};

}
