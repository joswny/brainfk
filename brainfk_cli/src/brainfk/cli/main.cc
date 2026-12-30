/// @file
/// @author Joe Sweeney
/// @date 9/3/26
#include <fmt/format.h>
#include <fmt/ranges.h>

#include <any>

#include "CLI/CLI.hpp"
#include "brainfk/logging.h"
#include "brainfk/parser/parse.h"
#include "brainfk/parser/token_stream.h"
#include "brainfk/parser/tokenize.h"
#include "brainfk/runtime/program.h"
#include "brainfk/runtime/state.h"

struct MainError {
  int code;
  std::string message;
};

MainError ToMainError(bfk::TokenizeError&& error) {
  return MainError{.code = 1, .message = fmt::format("{}", error)};
}

MainError ToMainError(const bfk::TokenizeError& error) {
  bfk::TokenizeError error_c{error};
  return ToMainError(std::move(error_c));
}

MainError ToMainError(bfk::ParseError&& error) {
  return MainError{.code = 1, .message = fmt::format("{}", error)};
}

MainError ToMainError(const bfk::ParseError& error) {
  bfk::ParseError error_c{error};
  return ToMainError(std::move(error_c));
}

MainError ToMainError(bfk::RuntimeError&& error) {
  return MainError{.code = 1, .message = fmt::format("{}", error)};
}

MainError ToMainError(const bfk::RuntimeError& error) {
  bfk::RuntimeError error_c{error};
  return ToMainError(std::move(error_c));
}

MainError ToMainError(CLI::ParseError&& error) {
  return MainError{.code = 1, .message = fmt::format("{}", error)};
}

MainError ToMainError(const CLI::ParseError& error) {
  CLI::ParseError error_c{error};
  return ToMainError(std::move(error_c));
}

enum class IoMode {};

struct Args {
  std::string program_source;
  bool execute;
  IoMode execution_io_mode;
  bool output_source;
  bool output_tokens;
  bool output_program;
  bool output_tape;
};

constexpr std::string_view kIndentPrefix = "|        ";

class AppRuntimeInput : public bfk::RuntimeInput {
 public:
  AppRuntimeInput(std::istream* cin, std::ostream* cout)
      : cin(cin), cout(cout) {}
  ~AppRuntimeInput() override = default;

  bfk::ResultAnd<size_t, bfk::RuntimeError> Read(
      std::span<bfk::BfkByte> dest) override {
    *cout << fmt::format("[Brainfk] input>");
    std::streamsize n =
        cin->readsome(reinterpret_cast<std::istream::char_type*>(dest.data()),
                      static_cast<std::streamsize>(dest.size()));
    *cout << "\n";
    return n;
  }

 private:
  std::istream* cin;
  std::ostream* cout;
};

class AppRuntimeOutput : public bfk::RuntimeOutput {
 public:
  explicit AppRuntimeOutput(std::ostream* cout) : cout(cout) {}
  ~AppRuntimeOutput() override = default;

  bfk::ResultAnd<size_t, bfk::RuntimeError> Write(
      std::span<const bfk::BfkByte> data) override {
    cout->write(reinterpret_cast<const std::ostream::char_type*>(data.data()),
                static_cast<std::streamsize>(data.size()));
    return data.size();
  }

 private:
  std::ostream* cout;
};

struct App {
  bfk::Result<int, MainError> Run(const Args& args) {
    std::basic_stringbuf<bfk::Tokenizer::CharType> program_source{};
    if (!args.program_source.empty()) {
      program_source.str(args.program_source);
    }

    auto output_source_cb = bfk::Defer([&] {
      if (args.output_source) {
        bfk::LogInfo(fmt::format(
            "program source\n{}\n",
            bfk::InsertBeforeLines(program_source.str(), kIndentPrefix)));
      }
    });

    std::basic_iostream<bfk::Tokenizer::CharType> tokenizer_input{
        &program_source};
    bfk::Tokenizer tokenizer{&tokenizer_input};

    bfk::TokenStream token_stream{};
    for (auto token_result : tokenizer) {
      if (token_result.IsError()) {
        return ToMainError(std::move(token_result).ToError());
      }
      token_stream.Enqueue(token_result.value());
    }
    const bfk::TokenStream token_stream_cpy{token_stream};
    auto output_tokens_cb = bfk::Defer([&] {
      if (args.output_tokens) {
        bfk::LogInfo(fmt::format(
            "tokens\n{}\n", bfk::InsertBeforeLines(format_as(token_stream_cpy),
                                                   kIndentPrefix)));
      }
    });

    bfk::InstructionParser instruction_parser{};
    std::vector<bfk::AnyInstruction> instructions{};
    const auto instruction_dest = std::ranges::subrange(
        std::back_inserter(instructions), std::unreachable_sentinel);
    auto parse_result =
        bfk::ParseAll(instruction_parser, token_stream, instruction_dest);
    if (parse_result.IsError()) {
      return ToMainError(std::move(parse_result).ToError());
    }

    bfk::Program program{};
    program.Push(instructions);

    auto output_program_cb = bfk::Defer([&] {
      if (args.output_program) {
        bfk::LogInfo(fmt::format(
            "program\n{}\n",
            bfk::InsertBeforeLines(format_as(program), kIndentPrefix)));
      }
    });

    if (args.execute) {
      AppRuntimeInput exec_state_input{cin, cout};
      AppRuntimeOutput exec_state_output{cout};
      bfk::RuntimeState exec_state{std::move(program), &exec_state_input,
                                   &exec_state_output};
      auto exec_result = exec_state.Run();
      if (exec_result.IsError()) {
        return ToMainError(std::move(exec_result).ToError());
      }

      if (args.output_tape) {
        bfk::LogInfo(fmt::format(
            "tape\n{}\n",
            bfk::InsertBeforeLines(fmt::format("{:m}", exec_state.tape()),
                                   kIndentPrefix)));
      }
    }

    return 0;
  }

  std::istream* cin;
  std::ostream* cout;
  std::ostream* cerr;
};

bfk::Result<int, MainError> DoMain(int argc, char** argv, std::istream* cin,
                                   std::ostream* cout, std::ostream* cerr) {
  auto log_handler = std::make_shared<bfk::OStreamLogHandler>(cerr);
  bfk::SetGlobalLogHandler(log_handler);

  CLI::App cli{};
  Args args{};

  cli.add_option("-s,--source", args.program_source, "The program source code");

  cli.add_flag("-e,--exec", args.execute, "Execute the referenced program");

  cli.add_flag("--output-source", args.output_source,
               "Output the program source code");

  cli.add_flag("--output-tokens", args.output_tokens,
               "Output the program's tokens");

  cli.add_flag("--output-program", args.output_program,
               "Output the compiled virtual machine code");

  cli.add_flag("--output-tape", args.output_tape,
               "Output the tape state after execution");

  try {
    cli.parse(argc, argv);
  } catch (const CLI::ParseError& err_) {
    CLI::ParseError err{err_};

    if (err.get_name() == "CallForHelp") {
      *cout << cli.help();
      return 0;
    }
    if (err.get_name() == "CallForAllHelp") {
      *cout << cli.help("", CLI::AppFormatMode::All);
      return 0;
    }
    if (err.get_name() == "CallForVersion") {
      *cout << cli.version();
      return 0;
    }

    return ToMainError(std::move(err));
  }

  App app{.cin = cin, .cout = cout, .cerr = cerr};
  return app.Run(args);
}

int main(int argc, char** argv) {
  bfk::Result<int, MainError> result =
      DoMain(argc, argv, &std::cin, &std::cout, &std::cerr);
  if (result.IsError()) {
    const MainError err = std::move(result).ToError();
    bfk::LogError(err.message);
    bfk::GlobalLogHandler()->Flush();
    return err.code;
  }
  return result.value();
}