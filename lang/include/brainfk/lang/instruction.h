/// @file
/// @author Joe Sweeney
/// @date 9/2/26
#ifndef BFK_LANG_INSTRUCTION_H
#define BFK_LANG_INSTRUCTION_H

#include <fmt/base.h>

#include <variant>

#include "brainfk/formatting.h"
#include "value.h"

namespace bfk {

class BFK_API Instruction {
 public:
  constexpr bool operator==(const Instruction& other) const = default;

 private:
};

class BFK_API MoveLeftInstruction : public Instruction {
 public:
  explicit MoveLeftInstruction(BfkUIntPtr offset) : offset_(offset) {}

  constexpr bool operator==(const MoveLeftInstruction& other) const = default;

  BfkUIntPtr offset() const { return offset_; }

 private:
  BfkUIntPtr offset_;
};

auto format_as(const MoveLeftInstruction& instruction) -> std::string;

class BFK_API MoveRightInstruction : public Instruction {
 public:
  explicit MoveRightInstruction(BfkUIntPtr offset) : offset_(offset) {}

  constexpr bool operator==(const MoveRightInstruction& other) const = default;

  BfkUIntPtr offset() const { return offset_; }

 private:
  BfkUIntPtr offset_;
};

auto format_as(const MoveRightInstruction& instruction) -> std::string;

class BFK_API AddInstruction : public Instruction {
 public:
  explicit AddInstruction(BfkByte amount) : amount_(amount) {}

  constexpr bool operator==(const AddInstruction& other) const = default;

  BfkByte amount() const { return amount_; }

 private:
  BfkByte amount_;
};

auto format_as(const AddInstruction& instruction) -> std::string;

class BFK_API SubInstruction : public Instruction {
 public:
  explicit SubInstruction(BfkByte amount) : amount_(amount) {}

  constexpr bool operator==(const SubInstruction& other) const = default;

  BfkByte amount() const { return amount_; }

 private:
  BfkByte amount_;
};

auto format_as(const SubInstruction& instruction) -> std::string;

class BFK_API InputInstruction : public Instruction {
 public:
  constexpr bool operator==(const InputInstruction& other) const = default;
};

auto format_as(const InputInstruction& instruction) -> std::string;

class BFK_API OutputInstruction : public Instruction {
 public:
  constexpr bool operator==(const OutputInstruction& other) const = default;
};

auto format_as(const OutputInstruction& instruction) -> std::string;

class BFK_API BranchInstruction : public Instruction {
 public:
  explicit BranchInstruction(BfkUIntPtr address) : address_(address) {}

  constexpr bool operator==(const BranchInstruction& other) const = default;

  BfkUIntPtr address() const { return address_; }
  void set_address(BfkUIntPtr address) { address_ = address; }

 private:
  BfkUIntPtr address_;
};

class BFK_API BranchZeroInstruction : public BranchInstruction {
 public:
  explicit BranchZeroInstruction(BfkUIntPtr address)
      : BranchInstruction(address) {}

  constexpr bool operator==(const BranchZeroInstruction& other) const = default;
};

auto format_as(const BranchZeroInstruction& instruction) -> std::string;

class BFK_API BranchNotZeroInstruction : public BranchInstruction {
 public:
  explicit BranchNotZeroInstruction(BfkUIntPtr address)
      : BranchInstruction(address) {}

  constexpr bool operator==(const BranchNotZeroInstruction& other) const =
      default;
};

auto format_as(const BranchNotZeroInstruction& instruction) -> std::string;

using AnyInstruction =
    std::variant<MoveLeftInstruction, MoveRightInstruction, AddInstruction,
                 SubInstruction, InputInstruction, OutputInstruction,
                 BranchZeroInstruction, BranchNotZeroInstruction>;

/// @brief Returns true if @p instruction is a branching instruction.
constexpr bool IsBranchInstruction(const AnyInstruction& instruction) {
  switch (instruction.index()) {
    case 6:
    case 7:
      return true;
    default:
      return false;
  }
}

}  // namespace bfk

#endif  // BFK_LANG_INSTRUCTION_H
