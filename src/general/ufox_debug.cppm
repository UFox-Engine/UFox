//
// Created by b-boy on 03.12.2026.
//
module;


#include <iostream>
#include <string>
#include <source_location>
#include <filesystem>

export module ufox_debug;

export namespace print {
enum class LogLevel {
  eInfo,
  eWarning,
  eError
};

struct FormatWithLocation {
  std::string_view format;
  std::source_location location;

  template<typename T>
  FormatWithLocation(const T& fmt,std::source_location loc = std::source_location::current())
      : format(fmt)
      , location(loc)
  {}
};


template<typename... Args>
    void log(LogLevel level, FormatWithLocation fmt, Args&&... args){
  // Extract only the filename (no full path)
  const std::string fileName = std::filesystem::path(fmt.location.file_name()).filename().string();

  std::string level_str;
  switch (level) {
  case LogLevel::eInfo:    level_str = "INFO";    break;
  case LogLevel::eWarning: level_str = "WARNING"; break;
  case LogLevel::eError:   level_str = "ERROR";   break;
  }

  std::string message = std::vformat(fmt.format, std::make_format_args(args...));

  // Clickable format: filename(line): [LEVEL] message
  // Double-click in the Output window / console jumps to the source line.
  std::cout << std::format("{}({}): [{}] {}\n",fileName,fmt.location.line(),level_str,message);
}
}

