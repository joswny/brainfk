/// @file
/// @author Joe Sweeney
/// @date 9/2/26
#ifndef BFK_STATE_H
#define BFK_STATE_H

#include <istream>
#include <ostream>

#include "brainfk/result.h"
#include "program.h"
#include "tape.h"

namespace bfk {

struct RuntimeOutOfMemoryError {
  friend std::string format_as(const RuntimeOutOfMemoryError& err) {
    return "runtime out of memory";
  }
};

using RuntimeError = std::variant<RuntimeOutOfMemoryError>;

/**
 * @brief Information about a run sequence.
 */
struct BFK_API RunInfo {
  int step_count;
};

class RuntimeInput {
 public:
  virtual ~RuntimeInput() = default;

  virtual ResultAnd<size_t, RuntimeError> Read(std::span<BfkByte> dest) = 0;
};

class RuntimeOutput {
 public:
  virtual ~RuntimeOutput() = default;

  virtual ResultAnd<size_t, RuntimeError> Write(
      std::span<const BfkByte> data) = 0;
};

class IStreamRuntimeInput : RuntimeInput {
 public:
  explicit IStreamRuntimeInput(std::istream* stream) : stream_(stream) {}

  ~IStreamRuntimeInput() override = default;

  ResultAnd<size_t, RuntimeError> Read(std::span<BfkByte> dest) override;

  std::istream* stream() { return stream_; }
  const std::istream* stream() const { return stream_; }

  void set_stream(std::istream* stream) { stream_ = stream; }

 private:
  std::istream* stream_;
};

class IStreamRuntimeOutput : RuntimeOutput {
public:
  explicit IStreamRuntimeOutput(std::ostream* stream) : stream_(stream) {}

  ~IStreamRuntimeOutput() override = default;

  ResultAnd<size_t, RuntimeError> Write(std::span<const BfkByte> data) override;

  std::ostream* stream() { return stream_; }
  const std::ostream* stream() const { return stream_; }

  void set_stream(std::ostream* stream) { stream_ = stream; }

private:
  std::ostream* stream_;
};

/// @brief The state of a running program.
class BFK_API RuntimeState {
 public:
  RuntimeState(Program&& program = {}, RuntimeInput* input = nullptr,
               RuntimeOutput* output = nullptr)
      : RuntimeState(std::move(program), 0, Tape{}, input, output) {}

  /// @brief Run a finite amount of instructions.
  /// @param n The (maximum) number of instructions to run.
  ResultAnd<RunInfo, RuntimeError> Step(BfkUIntPtr n = 1);

  /// @brief Run until there are no instructions left.
  ResultAnd<RunInfo, RuntimeError> Run();

  Program& program() { return program_; }
  const Program& program() const { return program_; }

  BfkUIntPtr program_counter() const { return program_counter_; }
  void set_program_counter(BfkUIntPtr pc) { program_counter_ = pc; }

  Tape& tape() { return tape_; }
  const Tape& tape() const { return tape_; }

  RuntimeInput* input() const { return input_; }

  void set_input(RuntimeInput* input) { input_ = input; }

  RuntimeOutput* output() const { return output_; }

  void set_output(RuntimeOutput* output) { output_ = output; }

 private:
  RuntimeState(Program&& program, BfkUIntPtr pc, Tape&& tape,
               RuntimeInput* input, RuntimeOutput* output)
      : program_(program),
        program_counter_(pc),
        tape_(tape),
        input_(input),
        output_(output) {}

  ResultAnd<RunInfo, RuntimeError> CallInstruction(
      const AnyInstruction& instruction);
  ResultAnd<RunInfo, RuntimeError> CallInstruction(
      const MoveLeftInstruction& instruction);
  ResultAnd<RunInfo, RuntimeError> CallInstruction(
      const MoveRightInstruction& instruction);
  ResultAnd<RunInfo, RuntimeError> CallInstruction(
      const AddInstruction& instruction);
  ResultAnd<RunInfo, RuntimeError> CallInstruction(
      const SubInstruction& instruction);
  ResultAnd<RunInfo, RuntimeError> CallInstruction(
      const InputInstruction& instruction);
  ResultAnd<RunInfo, RuntimeError> CallInstruction(
      const OutputInstruction& instruction);
  ResultAnd<RunInfo, RuntimeError> CallInstruction(
      const BranchZeroInstruction& instruction);
  ResultAnd<RunInfo, RuntimeError> CallInstruction(
      const BranchNotZeroInstruction& instruction);

  Program program_;
  BfkUIntPtr program_counter_;
  Tape tape_;
  RuntimeInput* input_;
  RuntimeOutput* output_;
};

}  // namespace bfk

#endif  // BFK_STATE_H
