#include <iostream>
#include <memory>

import ufox_engine_app;

int main() {
  try {
    std::unique_ptr<ufox::UFoxEngineApp> engine{};
    ufox::CreateUFoxEngine(engine);
    if (!engine) throw std::runtime_error("Failed to create engine");
    engine->execution();
  } catch (const std::exception& e) {
    std::cerr << e.what() << std::endl;
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}