/// @file
/// @author Joe Sweeney
/// @date 10/2/26
#ifndef BFK_COMMON_H
#define BFK_COMMON_H

#include <concepts>
#include <string_view>
#include <type_traits>
#include <utility>
#include <variant>

namespace bfk {

#ifndef BFK_EXPORTS
#define BFK_EXPORTS true
#endif

#if BFK_EXPORTS
#if defined(__GNUC__) && __GNUC__ >= 4
#define BFK_API __attribute__((visibility("default")))
#elif defined(_WIN32) || defined(__CYGWIN__)
#define BFK_API __declspec(dllexport)
#else
#define BFK_API
#endif
#else
#define BFK_API
#endif

#define BFK_PRAGMA(x) _Pragma(#x)

#if defined(__GNUC__)
#define BFK_UNREACHABLE __builtin_unreachable();
#elif defined(_MSC_VER)
#define BFK_UNREACHABLE __assume(false);
#else
#define BFK_UNREACHABLE
#endif

#if defined(__GNUC__)
#define BFK_WARNING(msg) BFK_PRAGMA(message(#msg))
#else
#define BFK_WARNING(msg)
#endif

#define BFK_NOT_IMPLEMENTED              \
  do {                                   \
    BFK_WARNING(code is not implemented) \
    BFK_UNREACHABLE                      \
  } while (0);

template <class T, class Other>
struct OtherIfVoid {
  using Type = T;
};

template <class T, class Other>
  requires std::is_void_v<T>
struct OtherIfVoid<T, Other> {
  using Type = Other;
};

struct Empty {
  friend auto format_as() -> std::string_view { return "empty"; }
};

static_assert(std::is_same_v<OtherIfVoid<void, Empty>::Type, Empty>,
              "OtherIfVoid<void, Empty>::Type should resolve to Empty");
static_assert(std::is_same_v<OtherIfVoid<Empty, int>::Type, Empty>,
              "OtherIfVoid<[non-void type], Empty>::Type should resolve to "
              "[non-void type]");

namespace detail {
template <class Variant, class Value, size_t... Is>
Variant MakeRuntimeVariantImpl(size_t index, const Value& value,
                               std::index_sequence<Is...>) {
  Variant result;
  // Matches the runtime index and constructs that alternative
  bool matched =
      ((index == Is ? (result.template emplace<Is>(value), true) : false) ||
       ...);
  if (!matched) {
    throw std::bad_variant_access{};
  }
  return result;
}

template <class Variant, class Value, size_t... Is>
Variant MakeRuntimeVariantImpl(size_t index, Value&& value,
                               std::index_sequence<Is...>) {
  Variant result;
  // Matches the runtime index and constructs that alternative
  bool matched =
      ((index == Is ? (result.template emplace<Is>(value), true) : false) ||
       ...);
  if (!matched) {
    throw std::bad_variant_access{};
  }
  return result;
}

template <class Variant, class Value>
Variant MakeRuntimeVariant(size_t index, const Value& value) {
  using IndexSequenceType =
      std::make_index_sequence<std::variant_size_v<Variant>>;
  return detail::MakeRuntimeVariantImpl<Variant, Value, IndexSequenceType>(
      index, value, IndexSequenceType{});
}

template <class Variant, class Value>
Variant MakeRuntimeVariant(size_t index, Value&& value) {
  using IndexSequenceType =
      std::make_index_sequence<std::variant_size_v<Variant>>;
  return detail::MakeRuntimeVariantImpl<Variant, Value, IndexSequenceType>(
      index, value, IndexSequenceType{});
}

}  // namespace detail

template <class Variant, class Value>
Variant MakeRuntimeVariant(size_t index, const Value& value) {
  return detail::MakeRuntimeVariantImpl<Variant, Value>(index, value);
}

template <class Variant, class Value>
Variant MakeRuntimeVariant(size_t index, Value&& value) {
  return detail::MakeRuntimeVariant<Variant, Value>(index, value);
}

template <class F>
  requires std::invocable<F>
struct ScopeGuard {
  constexpr ScopeGuard(F&& cb) : callback(cb) {}

  constexpr ScopeGuard(const F& cb) : callback(cb) {}

  constexpr ~ScopeGuard() { std::invoke(callback); }

  F callback;
};

template <class F>
  requires std::invocable<F>
ScopeGuard<F> Defer(F&& cb) {
  return ScopeGuard<F>(std::forward<F>(cb));
}

}  // namespace bfk

#endif  // BFK_COMMON_H
