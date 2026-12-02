//
// Created by b-boy on 01.12.2026.
//

module;

#include <ufox_engine_export.h>
#include <vulkan/vulkan_raii.hpp>

export module ufox_event;

import ufox_lib;

export namespace ufox::event {

struct UFOX_ENGINE_EXPORT ApplicationEventHandler {
protected:
  ~ApplicationEventHandler() = default;

public:
  virtual void onAwake()=0;
  virtual void onRun()=0;
  virtual void onClose()=0;
};

struct UFOX_ENGINE_EXPORT WindowEventHandler {
protected:
  ~WindowEventHandler() = default;

public:
  virtual void onResize(const vk::Extent2D& size)=0;
  virtual void onFocusGained()=0;
  virtual void onFocusLost()=0;
};

struct UFOX_ENGINE_EXPORT RuntimeEventHandler {
protected:
  ~RuntimeEventHandler() = default;
public:
  virtual void onStart() =0;
  virtual void onUpdate()=0;
  virtual void onLateUpdate()=0;
  virtual void onFixedUpdate()=0;
  virtual void onRender()=0;
};

struct UFOX_ENGINE_EXPORT RenderEventHandler {
protected:
  ~RenderEventHandler() = default;

public:
  virtual void onReconstructBuffers()=0;
  virtual void onUpdateBuffers()=0;
  virtual void onRecordCommands()=0;
};

}