/// @file
/// @author Joe Sweeney
/// @date 9/2/26
#include "brainfk/lang/instruction.h"

namespace bfk {

auto format_as(const MoveLeftInstruction& instruction) -> std::string {
  return fmt::format("MoveLeftInstruction{{.offset={}}}", instruction.offset());
}

auto format_as(const MoveRightInstruction& instruction) -> std::string {
  return fmt::format("MoveRightInstruction{{.offset={}}}",
                     instruction.offset());
}

auto format_as(const AddInstruction& instruction) -> std::string {
  return fmt::format("AddInstruction{{.amount={}}}", instruction.amount());
}

auto format_as(const SubInstruction& instruction) -> std::string {
  return fmt::format("SubInstruction{{.amount={}}}", instruction.amount());
}

auto format_as(const InputInstruction& instruction) -> std::string {
  return fmt::format("InputInstruction{{}}");
}

auto format_as(const OutputInstruction& instruction) -> std::string {
  return fmt::format("OutputInstruction{{}}");
}

auto format_as(const BranchZeroInstruction& instruction) -> std::string {
  return fmt::format("BranchZeroInstruction{{.address={}}}",
                     instruction.address());
}

auto format_as(const BranchNotZeroInstruction& instruction) -> std::string {
  return fmt::format("BranchNotZeroInstruction{{.address={}}}",
                     instruction.address());
}

}  // namespace bfk