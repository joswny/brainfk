/// @file
/// @author Joe Sweeney
/// @date 9/6/26
#ifndef BFK_FMT_UTILS_H
#define BFK_FMT_UTILS_H

#include <fmt/format.h>

#include <ranges>

#if BFK_TEST_SUPPORT

#include <gtest/gtest.h>

#include <ostream>
#endif

namespace bfk {

/// @brief Inserts a string before each line of a given string.
std::string InsertBeforeLines(std::string_view str, std::string_view prefix);

class DebugFormatter {
 public:
  DebugFormatter() : buffer_() {}

  DebugFormatter& Name(const std::string_view name) {
    buffer_.str(fmt::format("{}{{", name));
    return *this;
  }

  template <class T>
    requires fmt::formattable<T>
  DebugFormatter& UnnamedField(T field_value) {
    if (has_field_) {
      buffer_.str(", ");
    } else {
      has_field_ = true;
    }
    buffer_.str(fmt::format("{}", field_value));
    return *this;
  }

  template <class T>
    requires fmt::formattable<T>
  DebugFormatter& Field(const std::string_view field_name, T field_value) {
    if (has_field_) {
      buffer_.str(", ");
    } else {
      has_field_ = true;
    }
    buffer_.str(fmt::format(".{}={}", field_name, field_value));
    return *this;
  }

  std::string ToString() const { return buffer_.str(); }

 private:
  std::stringbuf buffer_;
  bool has_field_ = false;
};

#if BFK_TEST_SUPPORT

template <class T>
  requires fmt::formattable<T>
void PrintTo(const T& value, std::ostream* os) {
  *os << fmt::format("{}", value);
}

#endif

}  // namespace bfk

#endif  // BFK_FMT_UTILS_H
