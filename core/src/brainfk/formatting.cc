/// @file
/// @author Joe Sweeney
/// @date 12/24/26

#include "brainfk/formatting.h"

#include <algorithm>
#include <ranges>

namespace bfk {

std::string InsertBeforeLines(const std::string_view str,
                              const std::string_view prefix) {
  std::string result{};
  result.reserve(str.length() +
                 prefix.length() * std::ranges::count(str, '\n'));

  auto lines = std::views::split(str, '\n') | std::views::transform([](auto r) {
                 return std::string_view{r.begin(), r.end()};
               });
  for (const std::string_view line : lines) {
    result += prefix;
    result += line;
    result += '\n';
  }

  return result;
}

}  // namespace bfk
