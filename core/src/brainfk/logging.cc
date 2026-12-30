/// @file
/// @author Joe Sweeney
/// @date 12/29/26
#include "brainfk/logging.h"

namespace bfk {

std::string_view format_as(LogLevel value) {
  switch (value) {
    case LogLevel::kDebug:
      return "debug";
    case LogLevel::kTrace:
      return "trace";
    case LogLevel::kInfo:
      return "info";
    case LogLevel::kWarn:
      return "warn";
    case LogLevel::kError:
      return "error";
    default:
      BFK_UNREACHABLE
  }
}

static std::mutex g_log_handler_mutex{};
static std::shared_ptr<LogHandler> g_log_handler{nullptr};

std::shared_ptr<LogHandler> GlobalLogHandler() {
  std::lock_guard lock(g_log_handler_mutex);
  return g_log_handler;
}

void SetGlobalLogHandler(std::shared_ptr<LogHandler> handler) {
  std::lock_guard lock(g_log_handler_mutex);
  g_log_handler = std::move(handler);
}

}  // namespace bfk