/// @file
/// @author Joe Sweeney
/// @date 9/6/26
#ifndef BFK_ERRORS_H
#define BFK_ERRORS_H

#include <string_view>

#include "common.h"

namespace bfk {

/// @brief The base class for all application exceptions.
///
/// You should derive this when making custom exceptions instead of
/// std::exception. This class automatically manages compatability with the
/// standard exception interface.
class BFK_API Exception {
 public:
  Exception() noexcept = default;
  Exception(const Exception& other) noexcept = default;
  Exception(Exception&& other) noexcept = default;

  Exception& operator=(const Exception& other) noexcept = default;
  Exception& operator=(Exception&& other) noexcept = default;

  virtual ~Exception() = default;

  bool operator==(const Exception& other) const noexcept;
  bool operator!=(const Exception& other) const noexcept;

  /// @brief Returns an explanatory string.
  virtual std::string_view what() const noexcept { return ""; }
};

template <class T>
  requires std::is_base_of_v<Exception, T>
BFK_API auto format_as(const T& value) {
  return value.what();
}

}  // namespace bfk

#endif  // BFK_ERRORS_H
