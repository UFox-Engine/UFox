//
// Created by b-boy on 01.12.2026.
//

module;

#include <ufox_engine_export.h>
#include <vulkan/vulkan_raii.hpp>

export module ufox_event;

import ufox_lib;

export namespace ufox::event {


class  UFOX_ENGINE_EXPORT RuntimeEventHandler {
protected:
  ~RuntimeEventHandler() = default;

public:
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
    onStart();
  }
  void executeUpdate() {
    onUpdate();
  }
  void executeLateUpdate() {
    onLateUpdate();
  }
  void executeFixedUpdate() {
    onFixedUpdate();
  }
  void executeRender() {
    onRender();
  }
  void executeReconstructBuffers() {
    onReconstructBuffers();
  }
  void executeUpdateBuffers() {
    onUpdateBuffers();
  }
  void executeRecordCommands() {
    onRecordCommands();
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

private:
  virtual void onAppAwake()=0;
  virtual void onAppRun()=0;
  virtual void onAppClose()=0;
  virtual void onStart() =0;
  virtual void onUpdate()=0;
  virtual void onLateUpdate()=0;
  virtual void onFixedUpdate()=0;
  virtual void onRender()=0;
  virtual void onReconstructBuffers()=0;
  virtual void onUpdateBuffers()=0;
  virtual void onRecordCommands()=0;
  virtual void onWinResize(const vk::Extent2D& size)=0;
  virtual void onWinFocusGained()=0;
  virtual void onWinFocusLost()=0;
  virtual void onWinClose()=0;
};


}