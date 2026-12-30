/// @file
/// @author Joe Sweeney
/// @date 12/13/26
#ifndef BRAINFK_TOKENIZE_H
#define BRAINFK_TOKENIZE_H

#include <fmt/format.h>
#include <fmt/std.h>

#include <iosfwd>
#include <istream>
#include <optional>
#include <ranges>

#include "brainfk/common.h"
#include "brainfk/parser/span.h"
#include "brainfk/parser/token.h"
#include "brainfk/result.h"

namespace bfk {

enum class TokenizeErrorKind {
  kUnexpectedSymbol,
  kEOF,
};

constexpr auto format_as(TokenizeErrorKind error) -> std::string_view {
  switch (error) {
    case TokenizeErrorKind::kUnexpectedSymbol:
      return "unexpected symbol";
    case TokenizeErrorKind::kEOF:
      return "end of file";
    default:
      BFK_UNREACHABLE;
  }
}

class TokenizeError {
 public:
  TokenizeError(TokenizeErrorKind kind, ByteSpan span)
      : kind_(kind), span_(span) {}
  TokenizeError(TokenizeErrorKind kind, ByteSpan span, std::string&& source)
      : kind_(kind), span_(span), source_(source) {}

  constexpr bool operator==(const TokenizeError& other) const = default;

  TokenizeErrorKind kind() const { return kind_; }

  std::string_view source() const { return source_; }
  void set_source(std::string&& source) { source_ = std::move(source); }

  ByteSpan span() const { return span_; }
  void set_span(ByteSpan span) { span_ = span; }

  friend std::string format_as(const TokenizeError& error) {
    std::string source_piece = !error.source().empty()
                                   ? fmt::format(", .source={}", error.source())
                                   : std::string{};
    return fmt::format("TokenizeError{{{}, .span={}{}}}", error.kind(),
                       error.span(), source_piece);
  }

 private:
  TokenizeErrorKind kind_;
  ByteSpan span_;
  std::string source_;
};

/// @brief Converts character sequences into tokens.
class Tokenizer {
 public:
  using CharType = char;

  struct Iterator {
    using ValueType = Result<Token, TokenizeError>;

    bool operator==(const Iterator& other) const;

    bool operator!=(const Iterator& rhs) const {
      return !(this->operator==(rhs));
    }

    void operator++();
    const ValueType& operator*() const { return next.value(); }

    friend auto format_as(const Iterator& it) -> std::string {
      return fmt::format("TokenizerIterator{{.tokenizer={}, .next={}}}",
                         fmt::ptr(it.tokenizer), it.next);
    }

    Tokenizer* tokenizer;
    std::optional<ValueType> next;

   private:
    bool IsEnd() const { return tokenizer == nullptr; }
  };

  explicit Tokenizer(std::basic_istream<CharType>* input) : input_(input) {}

  /// @brief Returns true if there are more characters to parse.
  operator bool() const { return !Empty(); }

  /// @brief Returns true if there are no more characters to parse.
  bool Empty() const {
    const auto peek_result = Peek();
    return peek_result.IsError() &&
           peek_result.error().kind() == TokenizeErrorKind::kEOF;
  }

  /// @brief Reads the next token.
  /// @returns The token, otherwise an error.
  Result<Token, TokenizeError> Read();

  /// @brief Reads multiple tokens into a range.
  /// @returns The amount of tokens that were read and the first error, if any.
  template <class Range>
    requires std::ranges::output_range<Range, Token>
  Result<bfk::Empty, TokenizeError> Read(Range& range) {
    for (auto& token_dest : range) {
      auto result = Read();
      if (result.IsError()) {
        TokenizeError error = std::move(result).ToError();
        if (error.kind() == TokenizeErrorKind::kEOF) {
          return bfk::Empty{};
        }
        return error;
      }
      token_dest = std::move(result).ToValue();
    }

    return {};
  }

  /// @brief Peeks the next token; read the next token without advancing the
  /// byte position.
  /// @returns The token, otherwise an error.
  Result<Token, TokenizeError> Peek() const;

  /// @brief Peeks multiple tokens into a range.
  /// @returns The amount of tokens that were read and the first error, if any.
  template <class Range>
    requires std::ranges::output_range<Range, Token>
  Result<bfk::Empty, TokenizeError> Peek(Range& range) const {
    for (auto& token_dest : range) {
      auto result = Peek();
      if (result.IsError()) {
        return std::move(result).ToError();
      }
      token_dest = std::move(result).ToValue();
    }

    return {};
  }

  void Advance(UBytePosition n);
  void Seek(UBytePosition position);

  /// @brief Returns true if a given character is ignored.
  static constexpr bool IsIgnored(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
  }

  /// @brief Returns the current byte position.
  UBytePosition byte_position() const { return byte_position_; }

  std::basic_istream<char>* input() { return input_; }

  /// @brief Returns the input stream.
  const std::basic_istream<CharType>* input() const { return input_; }

  void set_input(std::basic_istream<CharType>* input) { input_ = input; }

  Iterator begin() {
    Iterator iter{.tokenizer = this, .next = std::nullopt};
    if (iter != end()) {
      ++iter;
    }
    return iter;
  }

  Iterator end() const {
    return Iterator{.tokenizer = nullptr, .next = std::nullopt};
  }

 private:
  UBytePosition byte_position_ = 0;
  std::basic_istream<char>* input_;
};

}  // namespace bfk

#endif  // BRAINFK_TOKENIZE_H
