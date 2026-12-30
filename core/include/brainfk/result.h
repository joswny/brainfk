/// @file
/// @author Joe Sweeney
/// @date 9/3/26

#ifndef BFK_RESULT_H
#define BFK_RESULT_H

#include <fmt/format.h>

#include <optional>
#include <string>
#include <string_view>
#include <utility>

#include "bitflags.h"
#include "common.h"
#include "errors.h"
#include "formatting.h"

namespace bfk {
enum class ResultState : uint8_t {
  kOk = 1 << 0,
  kError = 1 << 1,
};

BFK_BITFLAG_T(ResultState);

BFK_API auto format_as(ResultState value) -> std::string_view;

/// @brief An exception thrown when the value or error of a result is accessed
/// but doesnt exist.
template <class T>
class BFK_API BadResultAccess : public Exception {
 public:
  BadResultAccess(ResultState expected_state, const T& actual_value,
                  ResultState actual_state)
      : Exception(),
        expected_state_(expected_state),
        actual_value_(actual_value),
        actual_state_(actual_state),
        what_(GenerateWhat()) {}

  BadResultAccess(ResultState expected_state, T&& actual_value,
                  ResultState actual_state)
      : Exception(),
        expected_state_(expected_state),
        actual_value_(actual_value),
        actual_state_(actual_state),
        what_(GenerateWhat()) {}

  ~BadResultAccess() override = default;

  std::string_view what() const noexcept override { return what_; }

  const T& actual_value() const
    requires(!std::is_void_v<T>)
  {
    return actual_value_;
  }
  ResultState expected_state() const { return expected_state_; }
  ResultState actual_state() const { return actual_state_; }

 private:
  std::string GenerateWhat() const {
    if constexpr (fmt::formattable<T>) {
      return fmt::format(
          "Bad result access: expected state {}, but found value {} with "
          "state "
          "{}",
          expected_state(), actual_value(), actual_state());
    } else {
      return fmt::format(
          "Bad result access: expected state {}, but found value with state {}",
          expected_state(), actual_state());
    }
  }

  const ResultState expected_state_;
  OtherIfVoid<T, Empty>::Type actual_value_;
  const ResultState actual_state_;
  std::string what_;
};

template <class T>
concept ResultType = requires(const T& cr) {
  typename T::ValueType;
  typename T::ErrorType;

  { cr.IsOk() } -> std::same_as<bool>;
  { cr.IsError() } -> std::same_as<bool>;

  { cr.value() } -> std::same_as<const typename T::ValueType&>;
  { cr.error() } -> std::same_as<const typename T::ErrorType&>;
};

/// @brief A result which can have both a value and an error at the same time.
template <class V, class E>
class BFK_API ResultAnd final {
 public:
  using ValueType = V;
  using ErrorType = E;

  constexpr ResultAnd(V&& value_p)
      : state_(ResultState::kOk), value_(value_p), error_none_() {}

  constexpr ResultAnd(E&& error_p)
      : state_(ResultState::kError), value_none_(), error_(error_p) {}

  /// @brief Create a result with a value and no error.
  constexpr ResultAnd(const V& value_p)
      : state_(ResultState::kOk), value_(value_p), error_none_() {}

  /// @brief Create a result with an error and no value.
  constexpr ResultAnd(const E& error_p)
      : state_(ResultState::kError), value_none_(), error_(error_p) {}

  /// @brief Create a result with both a value and an error.
  constexpr ResultAnd(const V& value_p, const E& error_p)
      : state_(ResultState::kError | ResultState::kOk),
        value_(value_p),
        error_(error_p) {}

  constexpr ResultAnd(const ResultAnd& other) : state_(other.state_) {
    if (other.IsOk()) {
      std::construct_at(&value_, other.value());
    } else {
      value_none_ = {};
    }
    if (other.IsError()) {
      std::construct_at(&error_, other.error());
    } else {
      error_none_ = {};
    }
  }
  constexpr ResultAnd(ResultAnd&& other) noexcept : state_(other.state_) {
    if (other.IsOk()) {
      std::construct_at(&value_, other.value());
    } else {
      value_none_ = {};
    }
    if (other.IsError()) {
      std::construct_at(&error_, other.error());
    } else {
      error_none_ = {};
    }
  }

  constexpr friend void swap(ResultAnd& lhs, ResultAnd& rhs) noexcept {
    using std::swap;

    if (lhs.IsOk()) {
      if (rhs.IsOk()) {
        swap(lhs.value_, rhs.value_);
      } else {
        V lhs_value = std::move(lhs.value_);
        lhs.value_none_ = {};
        std::construct_at(&rhs.value_, std::move(lhs_value));
      }
    } else if (rhs.IsOk()) {
      V rhs_value = std::move(rhs.value_);
      rhs.value_none_ = {};
      std::construct_at(&lhs.value_, std::move(rhs_value));
    }
    if (lhs.IsError()) {
      if (rhs.IsError()) {
        swap(lhs.error_, rhs.error_);
      } else {
        E lhs_error = std::move(lhs.error_);
        lhs.error_none_ = {};
        std::construct_at(&rhs.error_, std::move(lhs_error));
      }
    } else if (rhs.IsError()) {
      E rhs_error = std::move(rhs.error_);
      rhs.error_none_ = {};
      std::construct_at(&lhs.error_, std::move(rhs_error));
    }
    swap(lhs.state_, rhs.state_);
  }

  constexpr ResultAnd& operator=(const ResultAnd& other) noexcept {
    using std::swap;
    ResultAnd buf{other};
    swap(*this, buf);
    return *this;
  };

  constexpr ResultAnd& operator=(ResultAnd&& other) noexcept {
    using std::swap;
    ResultAnd buf{other};
    swap(*this, buf);
    return *this;
  };

  constexpr ~ResultAnd() {
    if (IsOk()) {
      std::destroy_at<V>(&value_);
    }
    if (IsError()) {
      std::destroy_at<E>(&error_);
    }
  }

  constexpr bool operator==(const ResultAnd& other) const {
    if (IsOk()) {
      if (!(other.IsOk() && value() == other.value())) {
        return false;
      }
    } else if (other.IsOk()) {
      return false;
    }
    if (IsError()) {
      if (!(other.IsError() && error() == other.error())) {
        return false;
      }
    } else if (other.IsError()) {
      return false;
    }
    return true;
  }

  constexpr bool operator!=(const ResultAnd& other) const {
    return !(*this == other);
  }

  /// @brief Returns true if a value exists.
  constexpr bool IsOk() const { return TestFlag(state_, ResultState::kOk); }

  /// @brief Returns false if an error exists.
  constexpr bool IsError() const {
    return TestFlag(state_, ResultState::kError);
  }

  /// @brief Returns #value if it exists, otherwise a given alternative.
  /// @param other_value The alternative value.
  constexpr const V& Or(const V& other_value) const {
    return IsOk() ? value_ : other_value;
  }

  constexpr V&& ToValue() && {
    if (!IsOk()) {
      throw BadResultAccess{ResultState::kOk, error(), state_};
    }
    return std::move(value_);
  }

  constexpr E&& ToError() && {
    if (!IsError()) {
      throw BadResultAccess{ResultState::kError, value(), state_};
    }
    return std::move(error_);
  }

  constexpr ResultState state() const { return state_; }

  /// @brief Returns the value.
  /// @throws BadResultAccess If the value doesnt exist.
  constexpr const V& value() const {
    if (!IsOk()) {
      throw BadResultAccess{ResultState::kOk, error(), state_};
    }
    return value_;
  }

  /// @brief Returns the error.
  /// @throws BadResultAccess If the error doesnt exist.
  constexpr const E& error() const {
    if (!IsError()) {
      throw BadResultAccess{ResultState::kError, value(), state_};
    }
    return error_;
  }

 private:
  ResultState state_;
  union {
    V value_;
    Empty value_none_ = Empty{};
  };
  union {
    E error_;
    Empty error_none_ = Empty{};
  };
};

template <class V, class E>
  requires fmt::formattable<V> && fmt::formattable<E>
auto format_as(const ResultAnd<V, E>& result) -> std::string {
  constexpr ResultState kOkAndError = ResultState::kOk | ResultState::kError;

  switch (result.state()) {
    case ResultState::kOk:
      return fmt::format("Ok{{{}}}", result.value());
    case ResultState::kError:
      return fmt::format("Error{{{}}}", result.error());
    case kOkAndError:
      return fmt::format("ResultAnd{{.value={}, .error={}}}", result.value(),
                         result.error());
    default:
      BFK_UNREACHABLE
  }
}

/// @brief A result which can have either a value or an error.
template <class V, class E>
class BFK_API Result final {
 public:
  using ValueType = V;
  using ErrorType = E;

  constexpr Result()
    requires std::is_default_constructible_v<V>
      : Result(V{}) {}

  /// @brief Creates a successful result.
  constexpr Result(const V& value_p)
      : state_(ResultState::kOk), value_(value_p) {}

  /// @brief Creates a successful result.
  constexpr Result(V&& value_p) : state_(ResultState::kOk), value_(value_p) {}

  /// @brief Creates an error result.
  constexpr Result(const E& error_p)
      : state_(ResultState::kError), error_(error_p) {}

  /// @brief Creates an error result.
  constexpr Result(E&& error_p)
      : state_(ResultState::kError), error_(error_p) {}

  constexpr Result(const Result& other) {
    // use std::construct_at because non-trivial assignment operators may assume
    // the field is initialized.
    if (other.IsOk()) {
      std::construct_at(&value_, other.value_);
      state_ = ResultState::kOk;
    } else {
      std::construct_at(&error_, other.error_);
      state_ = ResultState::kError;
    }
  }

  constexpr Result(Result&& other) noexcept : state_(other.state()) {
    // use std::construct_at because non-trivial assignment operators may assume
    // the field is initialized.
    if (other.IsOk()) {
      std::construct_at(&value_, std::move(other).ToValue());
    } else {
      std::construct_at(&error_, std::move(other).ToError());
    }
  }

  friend void swap(Result& first, Result& second) noexcept
    requires std::swappable<V> && std::swappable<E>
  {
    using std::swap;

    if (first.IsOk() && second.IsOk()) {
      swap(first.value_, second.value_);
    } else if (first.IsOk() && second.IsError()) {
      V first_value = std::move(first.value_);
      E second_error = std::move(second.error_);
      std::construct_at(&first.error_, std::move(second_error));
      std::construct_at(&second.value_, std::move(first_value));
    } else if (first.IsError() && second.IsOk()) {
      E first_error = std::move(first.error_);
      V second_value = std::move(second.value_);
      std::construct_at(&first.value_, std::move(second_value));
      std::construct_at(&second.error_, std::move(first_error));
    } else if (first.IsError() && second.IsError()) {
      swap(first.error_, second.error_);
    }
    swap(first.state_, second.state_);
  }

  constexpr Result& operator=(const Result& other) noexcept {
    using std::swap;
    Result other_v{other};
    swap(*this, other_v);
    return *this;
  }

  constexpr Result& operator=(Result&& other) noexcept {
    using std::swap;
    Result other_v{other};
    swap(*this, other_v);
    return *this;
  }

  constexpr ~Result() {
    if (IsOk()) {
      std::destroy_at(&value_);
    } else {
      std::destroy_at(&error_);
    }
  }


  constexpr bool operator==(const Result& other) const {
    if (IsOk() && other.IsOk()) {
      return value() == other.value();
    }
    if (IsError() && other.IsError()) {
      return error() == other.error();
    }
    return false;
  }
  /// @brief An alias for #IsOk.
  // ReSharper disable once CppNonExplicitConversionOperator
  constexpr operator bool() const { return IsOk(); }

  /// @brief Returns true if a success.
  constexpr bool IsOk() const { return state() == ResultState::kOk; }

  /// @brief Returns true if an error.
  constexpr bool IsError() const { return state() == ResultState::kError; }

  /// @brief Returns #value if it exists, otherwise a given alternative.
  /// @param alt The alternative value.
  constexpr const V& Or(const V& alt) const { return IsOk() ? value() : alt; }

  constexpr V&& ToValue() && {
    if (!IsOk()) {
      throw BadResultAccess{ResultState::kOk, error(), state()};
    }
    return std::move(value_);
  }

  constexpr E&& ToError() && {
    if (!IsError()) {
      throw BadResultAccess{ResultState::kError, value(), state()};
    }
    return std::move(error_);
  }

  constexpr ResultState state() const { return state_; }

  /// @brief Returns the inner value.
  /// @throws BadResultAccess If there is no value.
  constexpr const V& value() const {
    if (!IsOk()) {
      throw BadResultAccess{ResultState::kOk, error(), state()};
    }
    return value_;
  }

  /// @brief Returns the inner error.
  /// @throws BadResultAccess If there is no error.
  constexpr const E& error() const {
    if (!IsError()) {
      throw BadResultAccess{ResultState::kError, value(), state()};
    }
    return error_;
  }

  friend std::string format_as(const Result<V, E>& result)
    requires fmt::formattable<V> && fmt::formattable<E>
  {
    if (result.IsOk()) {
      return fmt::format("Ok{{{}}}", result.value());
    }
    return fmt::format("Error{{{}}}", result.error());
  }

 private:
  ResultState state_;
  union {
    V value_;
    E error_;
  };
};

static_assert(ResultType<ResultAnd<char, int>>,
              "ResultAnd should implement ResultType");
static_assert(ResultType<Result<char, int>>,
              "ResultOr should implement ResultType");

}  // namespace bfk

#endif  // BFK_RESULT_H
