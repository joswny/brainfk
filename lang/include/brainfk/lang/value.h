/// @file
/// @author Joe Sweeney
/// @date 9/2/26
#ifndef BFK_LANG_VALUE_H
#define BFK_LANG_VALUE_H

#include <cstdint>
#include <string>

#include "brainfk/common.h"
#include "brainfk/result.h"

namespace bfk {

using BfkByte = uint8_t;

using BfkInt = int32_t;
using BfkLong = int64_t;
using BfkULong = uint64_t;

using BfkUIntPtr = BfkULong;
using BfkIntPtr = BfkLong;

enum class BfkValueType {
  kByte,
  kInt,
  kLong,
  kULong,
};

constexpr auto format_as(BfkValueType value) -> std::string_view {
  switch (value) {
    case BfkValueType::kByte:
      return "byte";
    case BfkValueType::kInt:
      return "int";
    case BfkValueType::kLong:
      return "long";
    case BfkValueType::kULong:
      return "ulong";
    default:
      BFK_UNREACHABLE
  }
}

enum class BfkCastError { NotCastable };

constexpr auto format_as(BfkCastError error) -> std::string_view {
  switch (error) {
    case BfkCastError::NotCastable:
      return "not castable";
    default:
      BFK_UNREACHABLE
  }
}

class BFK_API BfkValue {
 public:
  constexpr explicit BfkValue(BfkByte data)
      : data_({.b = data}), type_(BfkValueType::kByte) {}
  constexpr explicit BfkValue(BfkInt data)
      : data_({.i = data}), type_(BfkValueType::kInt) {}
  constexpr explicit BfkValue(BfkLong data)
      : data_({.l = data}), type_(BfkValueType::kLong) {}
  constexpr explicit BfkValue(BfkULong data)
      : data_({.ul = data}), type_(BfkValueType::kULong) {}

  constexpr explicit BfkValue(const BfkValue& other)
      : data_(other.data_), type_(other.type()) {}
  constexpr explicit BfkValue(BfkValue&& other) noexcept
      : data_(other.data_), type_(other.type()) {}

  constexpr ~BfkValue() = default;

  constexpr BfkValue& operator=(const BfkValue& other) {
    switch (other.type()) {
      case BfkValueType::kByte:
        data_.b = other.data_.b;
        break;
      case BfkValueType::kInt:
        data_.i = other.data_.i;
        break;
      case BfkValueType::kLong:
        data_.l = other.data_.l;
        break;
      case BfkValueType::kULong:
        data_.ul = other.data_.ul;
        break;
      default:
        BFK_UNREACHABLE;
    }
    return *this;
  }

  constexpr BfkValue& operator=(BfkValue&& other) noexcept {
    switch (other.type()) {
      case BfkValueType::kByte:
        data_.b = other.data_.b;
        break;
      case BfkValueType::kInt:
        data_.i = other.data_.i;
        break;
      case BfkValueType::kLong:
        data_.l = other.data_.l;
        break;
      case BfkValueType::kULong:
        data_.ul = other.data_.ul;
        break;
      default:
        BFK_UNREACHABLE;
    }
    return *this;
  }

  constexpr bool operator==(const BfkValue& other) const {
    switch (type()) {
      case BfkValueType::kByte:
        switch (other.type()) {
          case BfkValueType::kByte:
            return GetByte() == other.GetByte();
          case BfkValueType::kInt:
            return GetByte() == other.GetInt();
          case BfkValueType::kLong:
            return GetByte() == other.GetLong();
          case BfkValueType::kULong:
            return GetByte() == other.GetULong();
          default:
            BFK_UNREACHABLE;
        }
      case BfkValueType::kInt:
        switch (other.type()) {
          case BfkValueType::kByte:
            return GetInt() == other.GetByte();
          case BfkValueType::kInt:
            return GetInt() == other.GetInt();
          case BfkValueType::kLong:
            return GetInt() == other.GetLong();
          case BfkValueType::kULong:
            return GetInt() == other.GetULong();
          default:
            BFK_UNREACHABLE;
        }
      case BfkValueType::kLong:
        switch (other.type()) {
          case BfkValueType::kByte:
            return GetLong() == other.GetByte();
          case BfkValueType::kInt:
            return GetLong() == other.GetInt();
          case BfkValueType::kLong:
            return GetLong() == other.GetLong();
          case BfkValueType::kULong:
            return GetLong() == other.GetULong();
          default:
            BFK_UNREACHABLE;
        }
      case BfkValueType::kULong:
        switch (other.type()) {
          case BfkValueType::kByte:
            return GetULong() == other.GetByte();
          case BfkValueType::kInt:
            return GetULong() == other.GetInt();
          case BfkValueType::kLong:
            return GetULong() == other.GetLong();
          case BfkValueType::kULong:
            return GetULong() == other.GetULong();
          default:
            BFK_UNREACHABLE;
        }
      default:
        BFK_UNREACHABLE;
    }
  }
  constexpr bool operator!=(const BfkValue& other) const {
    return !(this->operator==(other));
  }

  constexpr bool StrictEquals(const BfkValue& other) const {
    return type() == other.type() && this->operator==(other);
  }

  constexpr bool StrictNotEquals(const BfkValue& other) const {
    return type() != other.type() || this->operator!=(other);
  }

  constexpr BfkByte GetByte() const { return data_.b; }

  constexpr BfkInt GetInt() const { return data_.i; }

  constexpr BfkLong GetLong() const { return data_.l; }

  constexpr BfkULong GetULong() const { return data_.ul; }

  constexpr BfkIntPtr GetIntPtr() const { return GetLong(); }

  constexpr BfkUIntPtr GetUIntPtr() const { return GetULong(); }

  constexpr BfkValue Cast(BfkValueType new_type) const {
    return BfkValue{TryCast(new_type).value()};
  }

  constexpr Result<BfkValue, BfkCastError> TryCast(
      BfkValueType new_type) const {
    switch (type()) {
      case BfkValueType::kByte:
        switch (new_type) {
          case BfkValueType::kByte:
            return BfkValue{GetByte()};
          case BfkValueType::kInt:
            return BfkValue{static_cast<BfkInt>(GetByte())};
          case BfkValueType::kLong:
            return BfkValue{static_cast<BfkLong>(GetByte())};
          case BfkValueType::kULong:
            return BfkValue{static_cast<BfkULong>(GetByte())};
          default:
            BFK_UNREACHABLE;
        }
      case BfkValueType::kInt:
        switch (new_type) {
          case BfkValueType::kByte:
            return BfkValue{static_cast<BfkByte>(GetInt())};
          case BfkValueType::kInt:
            return BfkValue{GetInt()};
          case BfkValueType::kLong:
            return BfkValue{static_cast<BfkLong>(GetInt())};
          case BfkValueType::kULong:
            return BfkValue{static_cast<BfkULong>(GetInt())};
          default:
            BFK_UNREACHABLE;
        }
      case BfkValueType::kLong:
        switch (new_type) {
          case BfkValueType::kByte:
            return BfkValue{static_cast<BfkByte>(GetLong())};
          case BfkValueType::kInt:
            return BfkValue{static_cast<BfkInt>(GetLong())};
          case BfkValueType::kLong:
            return BfkValue{(GetLong())};
          case BfkValueType::kULong:
            return BfkValue{static_cast<BfkULong>(GetLong())};
          default:
            BFK_UNREACHABLE;
        }
      case BfkValueType::kULong:
        switch (new_type) {
          case BfkValueType::kByte:
            return BfkValue{static_cast<BfkByte>(GetULong())};
          case BfkValueType::kInt:
            return BfkValue{static_cast<BfkInt>(GetULong())};
          case BfkValueType::kLong:
            return BfkValue{static_cast<BfkLong>(GetULong())};
          case BfkValueType::kULong:
            return BfkValue{(GetULong())};
          default:
            BFK_UNREACHABLE;
        }
      default:
        BFK_UNREACHABLE;
    }
  }

  constexpr BfkValueType type() const { return type_; }

 private:
  union Data {
    BfkByte b;
    BfkInt i;
    BfkLong l;
    BfkULong ul;
  };

  Data data_;
  BfkValueType type_;
};

auto format_as(const BfkValue& value) -> std::string;

}  // namespace bfk

#endif  // BFK_LANG_VALUE_H
