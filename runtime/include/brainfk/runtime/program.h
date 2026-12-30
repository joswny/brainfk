/// @file
/// @author Joe Sweeney
/// @date 9/2/26
#ifndef BFK_PROGRAM_H
#define BFK_PROGRAM_H

#include <fmt/format.h>
#include <fmt/ranges.h>
#include <fmt/std.h>

#include <type_traits>
#include <vector>

#include "brainfk/lang/instruction.h"

namespace bfk {

class Program;

/// @brief A list of instructions.
class BFK_API Program {
 public:
  using Iterator = std::vector<AnyInstruction>::iterator;
  using ConstIterator = std::vector<AnyInstruction>::const_iterator;

  Program() : instructions_() {}

  /// @brief Insert an instruction at a given index.
  void Insert(size_t index, const AnyInstruction& instruction) {
    instructions_.insert(
        instructions_.begin() +
            static_cast<std::vector<AnyInstruction>::difference_type>(index),
        instruction);
  }

  /// @brief Inserts multiple instructions, starting at a given index.
  template <class Range>
    requires std::ranges::range<Range> &&
             std::convertible_to<std::ranges::range_value_t<Range>,
                                 const AnyInstruction&>
  void Insert(const Range& range) {
    instructions_.insert(instructions_.end(), std::ranges::begin(range),
                         std::ranges::end(range));
  }

  /// @brief Insert an instruction at the end.
  void Push(AnyInstruction&& instruction) {
    instructions_.push_back(instruction);
  }

  /// @brief Insert a set of instructions at the end.
  template <class Range>
    requires std::ranges::range<Range> &&
             std::convertible_to<std::ranges::range_value_t<Range>,
                                 const AnyInstruction&>
  void Push(const Range& range) {
    instructions_.insert(instructions_.end(), std::ranges::begin(range),
                         std::ranges::end(range));
  }

  /// @brief Erases all the instructions.
  void Clear() { instructions_.clear(); }

  /// @brief Access the instruction at a given index.
  const AnyInstruction& At(size_t index) const {
    return instructions_.at(index);
  }

  /// @brief Returns true if #size is equal to zero.
  bool Empty() const { return instructions_.empty(); }

  Iterator begin() { return instructions_.begin(); }
  ConstIterator begin() const { return instructions_.begin(); }

  Iterator end() { return instructions_.end(); }
  ConstIterator end() const { return instructions_.end(); }

  /// @brief Returns the first instruction.
  Iterator front() { return instructions_.begin(); }

  /// @brief Returns the first instruction.
  ConstIterator front() const { return instructions_.begin(); }

  /// @brief Returns the last instruction.
  Iterator back() { return instructions_.end(); }

  /// @brief Returns the last instruction.
  ConstIterator back() const { return instructions_.end(); }

  /// @brief Returns the number of instructions.
  BfkUIntPtr size() const { return instructions_.size(); }

 private:
  friend auto format_as(const Program& program) -> std::string;

  std::vector<AnyInstruction> instructions_;
};

inline auto format_as(const Program& program) -> std::string {
  return fmt::format("Program{{{}}}", program.instructions_);
}

}  // namespace bfk

#endif  // BFK_PROGRAM_H
