/// @file
/// @author Joe Sweeney
/// @date 9/2/26
#include "brainfk/runtime/state.h"

namespace bfk {

ResultAnd<size_t, RuntimeError> IStreamRuntimeInput::Read(
    std::span<BfkByte> dest) {
  const std::streamsize n =
      stream_->readsome(reinterpret_cast<std::istream::char_type*>(dest.data()),
                        static_cast<std::streamsize>(dest.size()));
  return n;
}

ResultAnd<size_t, RuntimeError> IStreamRuntimeOutput::Write(
    std::span<const BfkByte> data) {
  stream_->write(reinterpret_cast<const std::ostream::char_type*>(data.data()),
                 static_cast<std::streamsize>(data.size()));
  return data.size();
}

ResultAnd<RunInfo, RuntimeError> RuntimeState::Step(BfkUIntPtr offset) {
  RunInfo run_info{0};

  for (int i = 0; i < offset; i++) {
    const AnyInstruction& instruction = program_.At(i);

    const ResultAnd<RunInfo, RuntimeError> instruction_result =
        CallInstruction(instruction);
    run_info.step_count += instruction_result.value().step_count;
    if (instruction_result.IsError()) {
      return ResultAnd<RunInfo, RuntimeError>{run_info,
                                              instruction_result.error()};
    }
  }

  return run_info;
}

ResultAnd<RunInfo, RuntimeError> RuntimeState::Run() {
  return Step(program_.size() - program_counter_);
}

ResultAnd<RunInfo, RuntimeError> RuntimeState::CallInstruction(
    const AnyInstruction& instruction) {
  switch (instruction.index()) {
    case 0:
      return CallInstruction(std::get<MoveLeftInstruction>(instruction));
    case 1:
      return CallInstruction(std::get<MoveRightInstruction>(instruction));
    case 2:
      return CallInstruction(std::get<AddInstruction>(instruction));
    case 3:
      return CallInstruction(std::get<SubInstruction>(instruction));
    case 4:
      return CallInstruction(std::get<InputInstruction>(instruction));
    case 5:
      return CallInstruction(std::get<OutputInstruction>(instruction));
    case 6:
      return CallInstruction(std::get<BranchZeroInstruction>(instruction));
    case 7:
      return CallInstruction(std::get<BranchNotZeroInstruction>(instruction));
    default:
      throw std::bad_variant_access{};
  }
}

ResultAnd<RunInfo, RuntimeError> RuntimeState::CallInstruction(
    const MoveLeftInstruction& instruction) {
  tape_.set_position(tape_.position() - instruction.offset());

  program_counter_++;
  return RunInfo{1};
}

ResultAnd<RunInfo, RuntimeError> RuntimeState::CallInstruction(
    const MoveRightInstruction& instruction) {
  tape_.set_position(tape_.position() + instruction.offset());

  program_counter_++;
  return RunInfo{1};
}

ResultAnd<RunInfo, RuntimeError> RuntimeState::CallInstruction(
    const AddInstruction& instruction) {
  tape_.Write(tape_.position(),
              tape_.ReadByte(tape_.position()) + instruction.amount());

  program_counter_++;
  return RunInfo{1};
}

ResultAnd<RunInfo, RuntimeError> RuntimeState::CallInstruction(
    const SubInstruction& instruction) {
  tape_.Write(tape_.position(),
              tape_.ReadByte(tape_.position()) - instruction.amount());

  program_counter_++;
  return RunInfo{1};
}

ResultAnd<RunInfo, RuntimeError> RuntimeState::CallInstruction(
    const InputInstruction& instruction) {
  BfkByte recv_input{};
  input()->Read(std::span(&recv_input, 1));
  tape_.Write(tape_.position(), recv_input);

  program_counter_++;
  return RunInfo{1};
}

ResultAnd<RunInfo, RuntimeError> RuntimeState::CallInstruction(
    const OutputInstruction& instruction) {
  const BfkByte output_value = tape_.ReadByte(tape_.position());
  output()->Write(std::span(&output_value, 1));

  program_counter_++;
  return RunInfo{1};
}

ResultAnd<RunInfo, RuntimeError> RuntimeState::CallInstruction(
    const BranchZeroInstruction& instruction) {
  if (tape_.ReadByte(tape_.position()) != 0) {
    program_counter_++;
    return RunInfo{1};
  }

  set_program_counter(instruction.address());

  program_counter_++;
  return RunInfo{1};
}

ResultAnd<RunInfo, RuntimeError> RuntimeState::CallInstruction(
    const BranchNotZeroInstruction& instruction) {
  if (tape_.ReadByte(tape_.position()) == 0) {
    program_counter_++;
    return RunInfo{1};
  }

  set_program_counter(instruction.address());
  program_counter_++;

  return RunInfo{1};
}

}  // namespace bfk
// brainfk