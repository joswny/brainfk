/// @file
/// @author Joe Sweeney
/// @date 9/3/26
#include "brainfk/result.h"

#include <string_view>

namespace bfk {

auto format_as(ResultState value) -> std::string_view {
  if (value == ResultState::kOk) {
    return std::string_view{"{Success}"};
  }
  if (value == ResultState::kError) {
    return std::string_view{"{Error}"};
  }
  if (TestFlag(value, ResultState::kOk | ResultState::kError)) {
    return std::string_view{"{Success, error}"};
  }
  BFK_UNREACHABLE;
}

}  // namespace bfk
