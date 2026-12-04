module;

#include <chrono>
#include <memory>
#include <SDL3/SDL_mouse.h>
#include <glm/glm.hpp>

#include <SDL3/SDL_events.h>

#include <vector>

#include "GLFW/glfw3.h"

export module ufox_input;


import ufox_gpu_lib;
import ufox_windowing;

// export  namespace input {
//         struct InputResource;
//         struct EventCallbackPool;
//
//         enum class CursorType {
//             eDefault,
//             eEWResize,
//             eNSResize,
//             eNWSEResize,
//             eNESWResize
//         };
//
//         enum class ActionPhase {
//             eWait,
//             eStart,
//             ePerform,
//             eEnd,
//             eReset,
//             eRepeat,
//             eSleep
//         };
//
//         enum class MouseButtonState {
//             eNone,
//             eDown,
//             eUp,
//             eHold,
//         };
//
//         enum class MouseButton {
//             eNone,eLeft, eRight, eMiddle
//         };
//
//
//         struct StandardCursorResource {
// #ifdef USE_SDL
//             using CursorHandle = SDL_Cursor;
//             using DestroyFunc = decltype(&SDL_DestroyCursor);
//
// #else
//             using CursorHandle = GLFWcursor;
//             using DestroyFunc = decltype(&glfwDestroyCursor);
// #endif
//
//
//
//             CursorType                                  currentCursor{CursorType::eDefault};
//             std::unique_ptr<CursorHandle, DestroyFunc>  defaultCursor{nullptr,nullptr};
//             std::unique_ptr<CursorHandle, DestroyFunc>  ewResizeCursor{nullptr,nullptr};
//             std::unique_ptr<CursorHandle, DestroyFunc>  nsResizeCursor{nullptr,nullptr};
//             std::unique_ptr<CursorHandle, DestroyFunc>  nwseResizeCursor{nullptr,nullptr};
//             std::unique_ptr<CursorHandle, DestroyFunc>  neswResizeCursor{nullptr,nullptr};
//
//             void ResetAll() {
//                 defaultCursor.reset();
//                 ewResizeCursor.reset();
//                 nsResizeCursor.reset();
//                 nwseResizeCursor.reset();
//                 neswResizeCursor.reset();
//             }
//         };
//
//         struct EventCallbackPool {
//             struct Handler {
//                 Handler(const Handler&) = delete;
//                 Handler(EventCallbackPool* p, std::size_t i) : pool(p), index(i) {}
//                 Handler() = default;
//                 Handler(Handler&& o) noexcept : pool(o.pool), index(o.index) { o.pool = nullptr; o.index = SIZE_MAX; }
//                 ~Handler() { disconnect(); }
//                 Handler& operator=(const Handler&) = delete;
//                 Handler& operator=(Handler&& o) noexcept { disconnect(); pool = o.pool; index = o.index; o.pool = nullptr; o.index = SIZE_MAX; return *this; }
//
//                 EventCallbackPool* pool = nullptr;
//                 std::size_t index = SIZE_MAX;
//
//                 void disconnect() { if (pool && index != SIZE_MAX) pool->unbind(index); pool = nullptr; index = SIZE_MAX; }
//                 [[nodiscard]] bool is_connected() const { return pool != nullptr; }
//             };
//
//             using Callback = std::function<void(InputResource&)>;
//
//             [[nodiscard]] Handler bind(Callback cb) {
//                 std::size_t idx = free_list.empty() ? callbacks.size() : free_list.back();
//                 if (free_list.empty()) {
//                     callbacks.emplace_back();
//                     active.push_back(false);
//                 } else {
//                     free_list.pop_back();
//                 }
//                 callbacks[idx] = std::move(cb);
//                 active[idx] = true;
//                 return {this, idx};
//             }
//
//             void unbind(std::size_t idx) {
//                 if (idx < active.size() && active[idx]) {
//                     active[idx] = false;
//                     free_list.push_back(idx);
//                     callbacks[idx] = nullptr;
//                 }
//             }
//
//             void clear() {
//                 for (std::size_t i = 0; i < active.size(); ++i) {
//                     unbind(i);
//                 }
//             }
//
//             void invoke(InputResource& input) const {
//                 for (std::size_t i = 0; i < active.size(); ++i) {
//                     if (active[i] && callbacks[i]) callbacks[i](input);
//                 }
//             }
//
//         private:
//             std::vector<Callback> callbacks;
//             std::vector<bool> active;
//             std::vector<std::size_t> free_list;
//         };
//
//         struct Action {
//             explicit Action(const std::string &name_, const std::chrono::milliseconds& timeout_) : id(utilities::GenerateUniqueID(name_)) , name(name_), timeout(timeout_) {
//                 debug::log(debug::LogLevel::eInfo, "InputAction CREATED: {} [id: {:#x}]", name, id);
//             }
//             ~Action() = default;
//
//             const uint32_t                          id;
//             const std::string                       name;
//             ActionPhase                             phase = ActionPhase::eSleep;
//             float                                   value1 = 0.0f;
//             float                                   value2 = 0.0f;
//             bool                                    isStarted{false};
//             bool                                    isPerformed{false};
//             bool                                    isEnded{false};
//             uint32_t                                triggerCount{0};
//
//             std::chrono::steady_clock::time_point   startTime = std::chrono::steady_clock::now();
//             std::chrono::milliseconds               timeout{1000};
//
//             void refresh() noexcept {
//                 if (phase == ActionPhase::eStart && isStarted) {
//                     phase = ActionPhase::ePerform;
//                 }else if (phase == ActionPhase::eEnd && isEnded) {
//                     phase = std::chrono::steady_clock::now() - startTime > timeout? ActionPhase::eReset : ActionPhase::eRepeat;
//                 }else if (phase == ActionPhase::eRepeat) {
//                     isStarted = false;
//                     isPerformed = false;
//                     isEnded = false;
//                     phase = ActionPhase::eWait;
//                 }
//                 else if (phase == ActionPhase::eReset) {
//                     isStarted = false;
//                     isPerformed = false;
//                     isEnded = false;
//                     triggerCount = 0;
//                     phase = ActionPhase::eSleep;
//                 }
//             }
//
//             void perform() noexcept {
//                 if (phase == ActionPhase::eStart) {
//                     triggerCount++;
//                     isStarted = true;
//                 }else if (phase == ActionPhase::ePerform && !isPerformed) {
//                     isPerformed = true;
//                 }else if (phase == ActionPhase::eEnd) {
//                     isEnded = true;
//                 }else if (phase == ActionPhase::eWait) {
//                     phase = std::chrono::steady_clock::now() - startTime > timeout? ActionPhase::eReset : ActionPhase::eWait;
//                 }
//             }
//         };
//
//         enum class MouseMotionState : uint8_t {
//             Idle,     // No movement
//             Moving,   // Delta > 0
//             Stopping  // Delta == 0, was Moving
//         };
//
//         constexpr  std::string MouseMotionStateToString(const MouseMotionState& state) {
//             switch (state) {
//                 case MouseMotionState::Moving: return "Moving";
//                 case MouseMotionState::Stopping: return "Stopping";
//                 case MouseMotionState::Idle: return "Idle";
//                 default: return "Unknown";
//             }
//         }
//
//         struct InputResource {
//
//             glm::ivec2 mousePosition{0,0};
//             glm::ivec2 mouseDelta{0, 0};
//             glm::ivec2 mouseWheel{0,0};
//
//             MouseMotionState mouseMotionState{MouseMotionState::Idle};
//             Action leftMouseButtonAction{"left-mouse-button", std::chrono::milliseconds{500}};
//             Action rightMouseButtonAction{"right-mouse-button", std::chrono::milliseconds{500}};
//             Action middleMouseButtonAction{"middle-mouse-button", std::chrono::milliseconds{500}};
//
//             EventCallbackPool onMouseMoveCallbackPool{};
//             EventCallbackPool onMouseStopCallbackPool{};
//             EventCallbackPool onMouseWheelCallbackPool{};
//
//             EventCallbackPool onLeftMouseButtonCallbackPool{};
//             EventCallbackPool onRightMouseButtonCallbackPool{};
//             EventCallbackPool onMiddleMouseButtonCallbackPool{};
//
//             bool mouseLeftButton{false}, mouseRightButton{false}, mouseMiddleButton{false};
//
//             void refresh() noexcept {
//                 mouseWheel = {0,0};
//                 leftMouseButtonAction.refresh();
//             }
//             void updateMouseDelta(const glm::ivec2& pos) noexcept { mouseDelta = pos - mousePosition; }
//             [[nodiscard]] float getMouseDeltaMagnitude() const noexcept { return glm::length(glm::vec2(mouseDelta)); }
//
//             void onMouseMove() {
//                 onMouseMoveCallbackPool.invoke(*this);
//             }
//
//             void onMouseStop() {
//                 onMouseStopCallbackPool.invoke(*this);
//             }
//
//             void onLeftMouseButton() {
//
//                 leftMouseButtonAction.perform();
//
//                 onLeftMouseButtonCallbackPool.invoke(*this);
//             }
//
//             void onRightMouseButton() {
//                 onRightMouseButtonCallbackPool.invoke(*this);
//             }
//
//             void onMiddleMouseButton() {
//                 onMiddleMouseButtonCallbackPool.invoke(*this);
//             }
//
//             void onMouseWheel() {
//                 onMouseWheelCallbackPool.invoke(*this);
//             }
//         };
//     }
//
// export  namespace ufox::input {
//     void RefreshResources(InputResource& res) {
//         res.refresh();
//     }
//
//     void UpdateGlobalMousePosition(const windowing::WindowResource& window, InputResource& res) {
//         switch (res.mouseMotionState) {
//         case MouseMotionState::Moving: {
//             res.onMouseMove();
//             res.mouseMotionState = MouseMotionState::Stopping;
//         }
//         case MouseMotionState::Stopping: {
//             res.onMouseStop();
//             res.mouseDelta = glm::ivec2{0,0};
//             res.mouseMotionState = MouseMotionState::Idle;
//         }
//         case MouseMotionState::Idle: {
//
//             float x,y;
//             SDL_GetGlobalMouseState(&x,&y);
//             x = x - static_cast<float>(window.position.x);
//             y = y - static_cast<float>(window.position.y);
//
//             glm::ivec2 pos = {static_cast<int>(x), static_cast<int>(y)};
//             res.updateMouseDelta(pos);
//
//             if (res.getMouseDeltaMagnitude() > 0.0f) {
//                 res.mousePosition = pos;
//                 res.mouseMotionState = MouseMotionState::Moving;
//             }
//         }
//         default: ;
//         }
//     }
//
//     void UpdateMouseButtonAction(InputResource& res) {
//         if (res.leftMouseButtonAction.phase != ActionPhase::eSleep) {
//             res.onLeftMouseButton();
//         }
//
//         if (res.rightMouseButtonAction.phase != ActionPhase::eSleep) {
//             res.onRightMouseButton();
//         }
//
//         if (res.middleMouseButtonAction.phase != ActionPhase::eSleep) {
//             res.onMiddleMouseButton();
//         }
//     }
//
//     void CatchMouseButton(InputResource& res, MouseButton button, ActionPhase phase, const float& value1, const float& value2) {
//         if (button == MouseButton::eLeft) {
//             res.leftMouseButtonAction.phase = phase;
//             res.leftMouseButtonAction.value1 = value1;
//             res.leftMouseButtonAction.value2 = value2;
//             res.leftMouseButtonAction.startTime = std::chrono::steady_clock::now();
//         }else if (button == MouseButton::eRight) {
//             res.rightMouseButtonAction.phase = phase;
//             res.rightMouseButtonAction.value1 = value1;
//             res.rightMouseButtonAction.value2 = value2;
//             res.rightMouseButtonAction.startTime = std::chrono::steady_clock::now();
//         }else if (button == MouseButton::eMiddle) {
//             res.middleMouseButtonAction.phase = phase;
//             res.middleMouseButtonAction.value1 = value1;
//             res.middleMouseButtonAction.value2 = value2;
//             res.middleMouseButtonAction.startTime = std::chrono::steady_clock::now();
//         }
//     }
//
//
//
// #ifdef USE_SDL
//     StandardCursorResource CreateStandardMouseCursor() {
//         StandardCursorResource resource{};
//
//         resource.defaultCursor      = {SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_DEFAULT), SDL_DestroyCursor};
//         resource.ewResizeCursor     = {SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_EW_RESIZE), SDL_DestroyCursor};
//         resource.nsResizeCursor     = {SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_NS_RESIZE), SDL_DestroyCursor};
//         resource.neswResizeCursor   = {SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_NESW_RESIZE), SDL_DestroyCursor};
//         resource.nwseResizeCursor   = {SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_NWSE_RESIZE), SDL_DestroyCursor};
//
//         return resource;
//     }
//     void SetStandardCursor(StandardCursorResource& resource, const CursorType& type) {
//         resource.currentCursor = type;
//
//         switch (type) {
//             case CursorType::eDefault: {
//                 SDL_SetCursor(resource.defaultCursor.get());
//                 break;
//             }
//             case CursorType::eEWResize: {
//                 SDL_SetCursor(resource.ewResizeCursor.get());
//                 break;
//             }
//             case CursorType::eNSResize: {
//                 SDL_SetCursor(resource.nsResizeCursor.get());
//                 break;
//             }
//             case CursorType::eNESWResize: {
//                 SDL_SetCursor(resource.neswResizeCursor.get());
//                 break;
//             }
//             case CursorType::eNWSEResize: {
//                 SDL_SetCursor(resource.nwseResizeCursor.get());
//                 break;
//             }
//             default:{
//                 resource.currentCursor = CursorType::eDefault;
//                 SDL_SetCursor(resource.defaultCursor.get());
//                 break;
//             }
//         }
//     }
// #else
//     StandardCursorResource CreateStandardMouseCursor() {
//         StandardCursorResource resource{};
//
//         resource.defaultCursor      = {glfwCreateStandardCursor(GLFW_ARROW_CURSOR), glfwDestroyCursor};
//         resource.ewResizeCursor     = {glfwCreateStandardCursor(GLFW_RESIZE_EW_CURSOR), glfwDestroyCursor};
//         resource.nsResizeCursor     = {glfwCreateStandardCursor(GLFW_RESIZE_NS_CURSOR), glfwDestroyCursor};
//         resource.neswResizeCursor   = {glfwCreateStandardCursor(GLFW_RESIZE_NWSE_CURSOR), glfwDestroyCursor};
//         resource.nwseResizeCursor   = {glfwCreateStandardCursor(GLFW_RESIZE_NESW_CURSOR), glfwDestroyCursor};
//
//         return resource;
//     }
//
//     void SetStandardCursor(StandardCursorResource& resource, const CursorType& type, const windowing::WindowResource& window) {
//         resource.currentCursor = type;
//
//         switch (type) {
//             case CursorType::eDefault: {
//                 glfwSetCursor(window.getHandle(),resource.defaultCursor.get());
//                 break;
//             }
//             case CursorType::eEWResize: {
//                 glfwSetCursor(window.getHandle(),resource.ewResizeCursor.get());
//                 break;
//             }
//             case CursorType::eNSResize: {
//                 glfwSetCursor(window.getHandle(),resource.nsResizeCursor.get());
//                 break;
//             }
//             case CursorType::eNESWResize: {
//                 glfwSetCursor(window.getHandle(),resource.neswResizeCursor.get());
//                 break;
//             }
//             case CursorType::eNWSEResize: {
//                 glfwSetCursor(window.getHandle(),resource.nwseResizeCursor.get());
//                 break;
//             }
//             default:{
//                 resource.currentCursor = CursorType::eDefault;
//                 glfwSetCursor(window.getHandle(),resource.defaultCursor.get());
//                 break;
//             }
//         }
//     }
//
// #endif
// }




