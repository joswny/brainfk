/// @file
/// @author Joe Sweeney
/// @date 10/2/26
#ifndef BFK_BITFLAGS_H
#define BFK_BITFLAGS_H
#include <type_traits>

namespace bfk {

#define BFK_BITFLAG_OPS(T)                                 \
  inline constexpr T operator|(const T lhs, const T rhs) { \
    using ValueType = std::underlying_type_t<T>;           \
    return static_cast<T>(static_cast<ValueType>(lhs) |    \
                          static_cast<ValueType>(rhs));    \
  }                                                        \
  inline constexpr T operator&(const T lhs, const T rhs) { \
    using ValueType = std::underlying_type_t<T>;           \
    return static_cast<T>(static_cast<ValueType>(lhs) &    \
                          static_cast<ValueType>(rhs));    \
  }

#define BFK_BITFLAG_T(t) BFK_BITFLAG_OPS(t)

template <class T>
bool TestFlag(const T flags, const T target) {
  using ValueType = std::underlying_type_t<T>;
  const auto casted_target = static_cast<ValueType>(target);
  return (static_cast<ValueType>(flags) & casted_target) != ValueType{};
}

}  // namespace bfk

#endif  // BFK_BITFLAGS_H
