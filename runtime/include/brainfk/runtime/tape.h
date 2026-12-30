/// @file
/// @author Joe Sweeney
/// @date 9/2/26
#ifndef BFK_RUNTIME_TAPE_H
#define BFK_RUNTIME_TAPE_H

#include <fmt/base.h>
#include <fmt/ranges.h>

#include <algorithm>
#include <cstring>
#include <iterator>

#include "brainfk/common.h"
#include "brainfk/lang/value.h"

namespace bfk {

class BFK_API TapeCell {
 public:
  static constexpr size_t kAlign = 8;
  static constexpr size_t kSize = 8;

  TapeCell() = default;

  std::array<BfkByte, kAlign> data() const { return data_; }

  void set_data(std::array<BfkByte, kSize> data) { data_ = data; }

 private:
  std::array<BfkByte, kSize> data_;
};

auto format_as(const TapeCell& cell) -> std::string;

/// @brief A 1-dimensional array of TapeCell instances.
class BFK_API Tape {
 public:
  static constexpr BfkUIntPtr kDefaultSize = 256;
  static constexpr BfkUIntPtr kBlockSize = 256;

  Tape() : Tape(kDefaultSize) {}
  explicit Tape(size_t size) : cells_(size), position_(0) {}

  /// @brief Ensure that at least a given amount of memory is available.
  ///
  /// Allocates more memory if there isn't enough space.
  void Reserve(BfkUIntPtr size);

  /// @brief Read cell data.
  /// @param addr The memory address.
  /// @return The cell data.
  BfkByte ReadByte(BfkUIntPtr addr) const;

  /// @brief Read cell data.
  /// @param addr The memory address.
  /// @return The cell data.
  BfkInt ReadInt(BfkUIntPtr addr) const;

  /// @brief Read cell data.
  /// @param addr The memory address.
  /// @return The cell data.
  BfkLong ReadLong(BfkUIntPtr addr) const;

  /// @brief Read cell data.
  /// @param addr The memory address.
  /// @return The cell data.
  BfkULong ReadULong(BfkUIntPtr addr) const;

  /// @brief Read cell data.
  /// @param addr The memory address.
  /// @return The cell data.
  BfkIntPtr ReadIntPtr(BfkUIntPtr addr) const { return ReadLong(addr); }

  /// @brief Read cell data.
  /// @param addr The memory address.
  /// @return The cell data.
  BfkUIntPtr ReadUIntPtr(BfkUIntPtr addr) const { return ReadULong(addr); }

  /// @brief Set the value of the current cell.
  /// @param addr The address to write at.
  /// @param value The new cell value.
  void Write(BfkUIntPtr addr, BfkByte value);

  /// @brief Set the value of the current cell.
  /// @param addr The address to write at.
  /// @param value The new cell value.
  void Write(BfkUIntPtr addr, BfkInt value);

  /// @brief Set the value of the current cell.
  /// @param addr The address to write at.
  /// @param value The new cell value.
  void Write(BfkUIntPtr addr, BfkLong value);

  /// @brief Set the value of the current cell.
  /// @param addr The address to write at.
  /// @param value The new cell value.
  void Write(BfkUIntPtr addr, BfkULong value);

  /// @brief Set the value of the current cell.
  /// @param addr The address to write at.
  /// @param value The new cell value.
  void Write(BfkUIntPtr addr, const BfkValue& value);

  /// @brief Sets the entire contents to an uninitialized state.
  void Clear();

  std::vector<uint8_t> ToBytes() const {
    std::vector<uint8_t> bytes{};
    bytes.reserve(size());
    for (const auto& cell : cells_) {
      bytes.insert(bytes.end(), cell.data().begin(), cell.data().end());
    }
    return bytes;
  }

  /// @brief Returns the size in bytes.
  BfkUIntPtr size() const { return cells_.size() * TapeCell::kSize; }

  /// @brief Returns the current underlying byte capacity.
  BfkUIntPtr max_size() const { return cells_.max_size(); }

  /// @brief Returns the position of the current cell.
  BfkUIntPtr position() const { return position_; }

  /// @brief Sets the current cell position.
  /// @throw std::out_of_range Thrown if @p position >= size().
  void set_position(BfkUIntPtr position) { position_ = position; }

 private:
  friend struct fmt::formatter<bfk::Tape>;

  static std::tuple<size_t, size_t> ResolveAddress(BfkUIntPtr addr);

  const TapeCell& cell(size_t index) const;
  void set_cell(size_t index, const TapeCell& cell);

  std::vector<TapeCell> cells_;
  BfkUIntPtr position_;
};

}  // namespace bfk

template <>
struct fmt::formatter<bfk::Tape> {
  enum class Presentation {
    kMemory,
    kStruct,
  };

  constexpr auto parse(format_parse_context& ctx) {
    auto it = ctx.begin(), end = ctx.end();
    if (it != end) {
      if (*it == 'm') {
        presentation = Presentation::kMemory;
        it++;
      } else if (*it == 's') {
        presentation = Presentation::kStruct;
        it++;
      }
    }
    if (it != end && *it != '}') {
      throw format_error("invalid format specifier for Tape");
    }
    return it;
  }

  auto format(const bfk::Tape& tape, format_context& ctx) const {
    constexpr int kRowByteCount = 8;

    switch (presentation) {
      case Presentation::kMemory: {
        std::string result{};
        for (int cell_idx = 0; cell_idx < tape.cells_.size(); cell_idx++) {
          const bfk::TapeCell& cell = tape.cells_[cell_idx];

          for (int cell_data_idx = 0; cell_data_idx < cell.data().size();
               cell_data_idx++) {
            const int address =
                (cell_idx * static_cast<int>(bfk::TapeCell::kSize)) +
                cell_data_idx;

            if (address % kRowByteCount == 0) {
              result += "[ ";
            }

            const bfk::BfkByte cell_byte = cell.data()[cell_data_idx];
            result += fmt::format("{:08b}", cell_byte);

            if ((address + 1) % kRowByteCount == 0) {
              result += " ]\n";
            } else {
              result += ' ';
            }
          }

          if (cell_idx != tape.cells_.size() - 1) {
            result += ' ';
          }
        }
        return fmt::format_to(ctx.out(), "{}", result);
      }
      case Presentation::kStruct:
        return fmt::format_to(ctx.out(), "Tape{{.cells={}, .position={}}}",
                              tape.cells_, tape.position_);
      default:
        BFK_UNREACHABLE
    }
  }

  Presentation presentation = Presentation::kStruct;
};

#endif  // BFK_RUNTIME_TAPE_H
