#include <funi/core/Logger.hpp>

#include <spdlog/spdlog.h>

void Logger::init() {
  spdlog::set_pattern("[%^%L%$] %v");

#ifdef NDEBUG
  spdlog::set_level(spdlog::level::info);
#else
  spdlog::set_level(spdlog::level::debug);
#endif
}
