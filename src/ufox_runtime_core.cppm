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

export  namespace ufox::runtime {
class UFOX_ENGINE_EXPORT RuntimeSystemBase {
    const ApplicationDataBase& appData;

public:
    explicit RuntimeSystemBase(const std::string_view id_, const ApplicationDataBase& appData_ ) : appData(appData_), id(id_) {}

    virtual ~RuntimeSystemBase() = default;

    // ── public non-virtual interface ──────────────────────────────────────
    void executeAppAwake() {
        onAppAwake();
    }

    void executeAppRun() {
        onAppRun();
    }

    void executeAppClose() {
        onAppClose();
    }

    void executeStart() {
        assert(appData.runtimeContext && "runtimeContext not installed by app");
        onStart(*appData.runtimeContext);
    }

    void executeUpdate() {
        assert(appData.runtimeContext && "runtimeContext not installed by app");
        onUpdate(*appData.runtimeContext);
    }

    void executeLateUpdate() {
        assert(appData.runtimeContext && "runtimeContext not installed by app");
        onLateUpdate(*appData.runtimeContext);
    }

    void executeFixedUpdate() {
        assert(appData.runtimeContext && "runtimeContext not installed by app");
        onFixedUpdate(*appData.runtimeContext);
    }

    void executeEvents() {
        assert(appData.runtimeContext && "runtimeContext not installed by app");
        onEvents(*appData.runtimeContext);
    }

    void executeRender() {
        onRender();
    }

    void executeReconstructBuffers() {
        onReconstructBuffers();
    }

    void executeUpdateBuffers(uint32_t imageIndex) {
        onUpdateBuffers(imageIndex);
    }

    void executeRecordCommands(const vk::raii::CommandBuffer& cmb,
                               uint32_t imageIndex,
                               const windowing::WindowResource& winResource,
                               const vk::RenderingAttachmentInfo& colorAttachment,
                               const vk::RenderingAttachmentInfo& stencilAttachment) {
        onRecordCommands(cmb, imageIndex, winResource, colorAttachment, stencilAttachment);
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

    void executePrepareRender() {
        onPrepareRender();
    }

    [[nodiscard]] const KeyID* getId() const noexcept { return &id; }

protected:
    const KeyID id{};

private:
    // ── hooks — override only what you need (empty defaults) ──────────────
    virtual void onAppAwake() {}
    virtual void onAppRun() {}
    virtual void onAppClose() {}

    virtual void onStart(const RunTimeContext&) {}
    virtual void onUpdate(const RunTimeContext&) {}
    virtual void onLateUpdate(const RunTimeContext&) {}
    virtual void onFixedUpdate(const RunTimeContext&) {}
    virtual void onEvents(const RunTimeContext&) {}

    virtual void onRender() {}
    virtual void onPrepareRender() {}

    virtual void onReconstructBuffers() {}
    virtual void onUpdateBuffers(uint32_t /*imageIndex*/) {}
    virtual void onRecordCommands(const vk::raii::CommandBuffer&,
                                  uint32_t,
                                  const windowing::WindowResource&,
                                  const vk::RenderingAttachmentInfo&,
                                  const vk::RenderingAttachmentInfo&) {}

    virtual void onWinResize(const vk::Extent2D&) {}
    virtual void onWinFocusGained() {}
    virtual void onWinFocusLost() {}
    virtual void onWinClose() {}
};


void UFOX_ENGINE_EXPORT MakeApplicationData(std::unique_ptr<ApplicationDataBase>& appData ,std::string_view engineTitle,std::string_view engineVersion, const vk::Extent2D screenSize) {
    appData = std::make_unique<ApplicationDataBase>(engineTitle, engineVersion);
    appData->runtimeContext = std::make_unique<RunTimeContext>();
    appData->runtimeContext->appData    = appData.get();
    appData->runtimeContext->screenSize = screenSize;
    appData->runtimeContext->reset();
}
}