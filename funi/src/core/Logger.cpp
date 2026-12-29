#include <funi/core/Logger.hpp>

#include <spdlog/spdlog.h>

void Logger::init() {
  spdlog::set_pattern("[%^%L%$] %v");

#ifdef NDEBUG
// TODO: Change this before *actual* release
  spdlog::set_level(spdlog::level::debug);
#else
  spdlog::set_level(spdlog::level::debug);
#endif
}
