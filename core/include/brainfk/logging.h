/// @file
/// @author Joe Sweeney
/// @date 12/29/26
#ifndef BRAINFK_LOGGING_H
#define BRAINFK_LOGGING_H

#include <memory>
#include <mutex>
#include <ostream>
#include <string>

#if BFK_TEST_SUPPORT
#include <gtest/gtest.h>
#endif

#include "brainfk/common.h"
#include "fmt/format.h"

namespace bfk {

/// @brief A level of importance for log messages.
enum class LogLevel {
  kTrace,
  kDebug,
  kInfo,
  kWarn,
  kError,
};

std::string_view format_as(LogLevel value);

/// @brief A log request sent to a LogHandler.
struct LogRecord {
  /// @brief The message to log.
  std::string message;

  /// @brief The log level of the message.
  LogLevel level;
};

/// @brief Handles LogRecord requests; responsible for performing the logging
/// itself.
/// @threadsafe
class LogHandler {
 public:
  virtual ~LogHandler() = default;

  /// @brief Log a message.
  ///
  /// The implementation is not required to immediately send the record;
  /// it may save and do the logging at a later time. However, all log
  /// submissions <b>must</b> occur in the order they were requested.
  virtual void Log(LogRecord&& record) = 0;

  /// @brief Calls #Log with LogLevel::kDebug.
  void Debug(std::string&& message) {
    Log(LogRecord{message, LogLevel::kDebug});
  }

  /// @brief Calls #Log with LogLevel::kTrace.
  void Trace(std::string&& message) {
    Log(LogRecord{message, LogLevel::kTrace});
  }

  /// @brief Calls #Log with LogLevel::kInfo.
  void Info(std::string&& message) { Log(LogRecord{message, LogLevel::kInfo}); }

  /// @brief Calls #Log with LogLevel::kWarn.
  void Warn(std::string&& message) { Log(LogRecord{message, LogLevel::kWarn}); }

  /// @brief Calls #Log with LogLevel::kError.
  void Error(std::string&& message) {
    Log(LogRecord{message, LogLevel::kError});
  }

  /// @brief Force all ongoing log requests to be submitted.
  ///
  /// The base class implementation is a no-op. Override if your implementation
  /// is non-eager.
  virtual void Flush() {}
};

/// @brief Returns the globally registered LogHandler, or nullptr if none have
/// been registered.
/// @threadsafe
std::shared_ptr<LogHandler> GlobalLogHandler();

/// @brief Sets the globally registered LogHandler.
/// @threadsafe
void SetGlobalLogHandler(std::shared_ptr<LogHandler> handler);

/// @brief Calls LogRecord#Log on GlobalLogHandler.
inline void Log(LogRecord&& record) {
  GlobalLogHandler()->Log(std::move(record));
}

/// @brief Calls LogRecord#Debug on GlobalLogHandler.
inline void LogDebug(std::string&& message) {
  GlobalLogHandler()->Debug(std::move(message));
}

/// @brief Calls LogRecord#Trace on GlobalLogHandler.
inline void LogTrace(std::string&& message) {
  GlobalLogHandler()->Trace(std::move(message));
}

/// @brief Calls LogRecord#Info on GlobalLogHandler.
inline void LogInfo(std::string&& message) {
  GlobalLogHandler()->Info(std::move(message));
}

/// @brief Calls LogRecord#Warn on GlobalLogHandler.
inline void LogWarn(std::string&& message) {
  GlobalLogHandler()->Warn(std::move(message));
}

/// @brief Calls LogRecord#Error on GlobalLogHandler.
inline void LogError(std::string&& message) {
  GlobalLogHandler()->Error(std::move(message));
}

/// @brief Calls LogRecord#Debug on GlobalLogHandler.
inline void LogDebug(std::string_view message) {
  GlobalLogHandler()->Debug(std::string(message));
}

/// @brief Calls LogRecord#Trace on GlobalLogHandler.
inline void LogTrace(std::string_view message) {
  GlobalLogHandler()->Trace(std::string(message));
}

/// @brief Calls LogRecord#Info on GlobalLogHandler.
inline void LogInfo(std::string_view message) {
  GlobalLogHandler()->Info(std::string(message));
}

/// @brief Calls LogRecord#Warn on GlobalLogHandler.
inline void LogWarn(std::string_view message) {
  GlobalLogHandler()->Warn(std::string(message));
}

/// @brief Calls LogRecord#Error on GlobalLogHandler.
inline void LogError(std::string_view message) {
  GlobalLogHandler()->Error(std::string(message));
}

/// @brief A LogHandler that ignores all log requests.
class NoopLogHandler : public LogHandler {
 public:
  NoopLogHandler() = default;

  void Log(LogRecord&& record) override {}
};

/// @brief A LogHandler that writes logs to an std::ostream.
class OStreamLogHandler : public LogHandler {
 public:
  OStreamLogHandler(std::ostream* stream, LogLevel level = LogLevel::kInfo)
      : level_(level), stream_(stream) {}

  void Log(LogRecord&& record) override {
    std::lock_guard guard_{mutex_};

    if (record.level < level_) {
      return;
    }

    *stream_ << fmt::format("[{}]: {}\n", record.level, record.message);
  }

  void Flush() override {
    std::lock_guard guard_{mutex_};
    stream_->flush();
  }

  /// @brief Returns minimum accepted log level.
  LogLevel level() const {
    std::lock_guard guard_{mutex_};
    return level_;
  }

  /// @brief Sets the minimum accepted log level.
  void set_level(LogLevel level) {
    std::lock_guard guard_{mutex_};
    level_ = level;
  }

  /// @brief Returns the underlying stream.
  std::ostream* stream() const {
    std::lock_guard guard_{mutex_};
    return stream_;
  }
  /// @brief Sets the underlying stream.
  void set_stream(std::ostream* stream) {
    std::lock_guard guard_{mutex_};
    stream_ = stream;
  }

 private:
  mutable std::mutex mutex_;
  LogLevel level_;
  std::ostream* stream_;
};

#if BFK_TEST_SUPPORT

class LoggingTestEventListener : public testing::EmptyTestEventListener {};

#endif

}  // namespace bfk

#endif  // BRAINFK_LOGGING_H
