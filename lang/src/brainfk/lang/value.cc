/// @file
/// @author Joe Sweeney
/// @date 9/2/26
#include "brainfk/lang/value.h"

#include <fmt/format.h>

#include "brainfk/common.h"
#include "brainfk/result.h"

namespace bfk {

auto format_as(const BfkValue& value) -> std::string {
  std::string value_string;
  switch (value.type()) {
    case BfkValueType::kByte:
      value_string = fmt::format("{}", value.GetByte());
      break;
    case BfkValueType::kInt:
      value_string = fmt::format("{}", value.GetInt());
      break;
    case BfkValueType::kLong:
      value_string = fmt::format("{}", value.GetLong());
      break;
    case BfkValueType::kULong:
      value_string = fmt::format("{}", value.GetULong());
      break;
    default:
      BFK_UNREACHABLE;
  }
  return fmt::format("BfkValue{{{} {}}}", value.type(),
                     std::move(value_string));
}

}  // namespace bfk