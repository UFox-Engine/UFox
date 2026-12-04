//
// Created by Puwiwad on 04.10.2025.
//
module;

#include <memory>
#include <vulkan/vulkan_raii.hpp>

export module ufox_engine_app;

import glm;
import ufox_engine_lib;
import ufox_engine_core;
import ufox_gui_lib;
import ufox_gui_core;
import ufox_geometry_lib;
import ufox_geometry_core;
import ufox_render_lib;
import ufox_render_core;
import ufox_font_lib;
import ufox_font_core;
import ufox_debug;
import ufox_key;
import ufox_runtime_lib;
import ufox_runtime_core;


export namespace ufox {

inline const auto UFOX_ENGINE_ID      = KeyID{"UFox"};
inline const auto UFOX_ENGINE_VERSION = KeyID{"0.1.0"};



    class UFoxEngineApp {

    public:
        explicit UFoxEngineApp() {}

        void execution() {
            appStart();
            appRun();
            appClose();
        }

    private:
        std::unique_ptr<runtime::ApplicationDataBase>           appDataBase{};
        std::unique_ptr<engine::UFoxWindow>                     window{};
        std::optional<geometry::MeshManager>                    meshManager{};
        std::optional<render::TextureManager>                   textureManager{};
        std::optional<font::GlyphManager>                       glyphManager{};
        std::optional<gui::UIDocument>                          document{};

        void appStart() {
            const vk::Extent2D winSize{800,800};
            runtime::MakeApplicationData(appDataBase, UFOX_ENGINE_ID.data,UFOX_ENGINE_VERSION.data, winSize);
            engine::CreateUFoxWindow(window, UFOX_ENGINE_ID.data + " " + UFOX_ENGINE_VERSION.data, winSize.width, winSize.width);
            runtime::SetApplicationDataGPUResource(appDataBase, window->gpuResource);
            // create only what the test needs
            meshManager.emplace(*appDataBase);
            window->addSystem(KeyID{geometry::MESH_MANAGER_KEY_NAME}, &*meshManager);
            textureManager.emplace(*appDataBase);
            window->addSystem(KeyID{render::TEXTURE_MANAGER_KEY_NAME}, &*textureManager);
            glyphManager.emplace(*appDataBase, *textureManager);
            window->addSystem(KeyID{font::GLYPH_MANAGER_KEY_NAME}, &*glyphManager);
            document.emplace(*window, *appDataBase, *meshManager, *glyphManager, *textureManager);





        }

        void appRun() {
            window->run();
        }

        void appClose() {

            window->removeSystem(geometry::MESH_MANAGER_KEY);
            window->removeSystem(render::TEXTURE_MANAGER_KEY);
            window->removeSystem(font::GLYPH_MANAGER_KEY);
        }
    };

    void CreateUFoxEngine(std::unique_ptr<UFoxEngineApp>& app) {
        app = std::make_unique<UFoxEngineApp>();
    }
}