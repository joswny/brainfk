/// @file
/// @author Joe Sweeney
/// @date 10/2/26
#ifndef BFK_UNICODE_H
#define BFK_UNICODE_H

#include <cstddef>

#include "result.h"

namespace bfk {

#if __cplusplus >= 202002L
using Char8 = char8_t;
#else
using Char8 = uint32_t;
#endif

enum class CharConvError {
  kOutOfRange,
};

constexpr Result<char, CharConvError> ToChar(Char8 ch);

constexpr Char8 ToChar8(char ch);

}  // namespace bfk

#endif  // BFK_UNICODE_H
