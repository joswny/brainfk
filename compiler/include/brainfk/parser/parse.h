/// @file
/// @author Joe Sweeney
/// @date 12/14/26
#ifndef BRAINFK_PARSE_H
#define BRAINFK_PARSE_H

#include <span>
#include <utility>

#include "brainfk/lang/instruction.h"
#include "brainfk/parser/span.h"
#include "brainfk/parser/token_stream.h"
#include "brainfk/result.h"

namespace bfk {

enum class ParseErrorKind {
  kNoMatch,
  kUnclosedBranch,
};

auto format_as(ParseErrorKind kind) -> std::string_view;

class ParseError {
 public:
  ParseError(ParseErrorKind kind, size_t token_position,
             std::vector<Token> tokens)
      : kind_(kind),
        token_position_(token_position),
        tokens_(std::move(tokens)) {}

  ParseErrorKind kind() const { return kind_; }

  void set_kind(ParseErrorKind kind) { kind_ = kind; }

  size_t token_position() const { return token_position_; }

  void set_token_position(size_t token_position) {
    token_position_ = token_position;
  }

  size_t token_end() const { return token_position() + tokens().size(); }

  const std::vector<Token>& tokens() const { return tokens_; }

  void set_tokens(std::vector<Token>&& tokens) { tokens_ = tokens; }

 private:
  ParseErrorKind kind_;
  size_t token_position_;
  std::vector<Token> tokens_;
};

auto format_as(const ParseError& error) -> std::string;

namespace detail {

template <class T>
concept Parser = requires(T& t, TokenStream& ts) {
  typename T::ValueType;

  { Parse(t, ts) } -> std::same_as<Result<typename T::ValueType, ParseError>>;
};

template <class T>
concept Combinator = Parser<T>;

class TokenParser {
 public:
  using ValueType = Empty;

  explicit TokenParser(TokenKind token_kind) : token_kind_(token_kind) {}

  TokenKind token_kind() const { return token_kind_; }
  void set_token_kind(TokenKind kind) { token_kind_ = kind; }

 private:
  TokenKind token_kind_;
};

Result<TokenParser::ValueType, ParseError> Parse(const TokenParser& parser,
                                                 TokenStream& tokens);

template <class... ArgParsers>
  requires(Parser<ArgParsers> && ...)
class OneOfParser {
 public:
  using ValueType = std::variant<typename ArgParsers::ValueType...>;

  explicit OneOfParser(const ArgParsers&... p_arg_parsers)
      : arg_parsers_(std::make_tuple(p_arg_parsers...)) {}

  explicit OneOfParser(ArgParsers&&... p_arg_parsers)
      : arg_parsers_(std::make_tuple(p_arg_parsers...)) {}

  const std::tuple<ArgParsers...>& arg_parsers() const { return arg_parsers_; }

  void set_arg_parsers(const std::tuple<ArgParsers...>& arg_parsers) {
    arg_parsers_ = arg_parsers;
  }

 private:
  std::tuple<ArgParsers...> arg_parsers_;
};

template <class... ArgParsers>
Result<typename OneOfParser<ArgParsers...>::ValueType, ParseError> Parse(
    const OneOfParser<ArgParsers...>& parser, TokenStream& tokens) {
  size_t token_position = tokens.position();
  size_t token_end = token_position;

  size_t arg_parser_index = 0;
  std::optional<
      Result<typename OneOfParser<ArgParsers...>::ValueType, ParseError>>
      result = std::nullopt;
  std::apply(
      [&](const auto&... arg_parsers) {
        bool _ = ([&] {
          const auto parse_result = Parse(arg_parsers, tokens);

          if (parse_result.IsOk()) {
            result = MakeRuntimeVariant<
                typename OneOfParser<ArgParsers...>::ValueType,
                typename decltype(parse_result)::ValueType>(
                arg_parser_index, std::move(parse_result.value()));
            return true;
          }

          const ParseError& err = parse_result.error();
          if (err.kind() == ParseErrorKind::kNoMatch) {
            token_position = std::min(token_position, err.token_position());
            token_end = std::max(token_end, err.token_end());
            return false;
          }
          result = err;
          return true;
        }() && ...);
      },
      parser.arg_parsers());

  std::vector<Token> err_tokens{};
  err_tokens.reserve(token_end - token_position);
  std::copy(
      tokens.begin() + static_cast<TokenStream::ConstIterator::difference_type>(
                           token_position),
      tokens.begin() +
          static_cast<TokenStream::ConstIterator::difference_type>(token_end),
      err_tokens.begin());
  return ParseError{ParseErrorKind::kNoMatch, token_position, err_tokens};
}

}  // namespace detail

template <class T, class Dest>
  requires detail::Parser<T> &&
           std::ranges::output_range<Dest, typename T::ValueType>
ResultAnd<size_t, ParseError> ParseAll(T& parser, TokenStream& token_stream,
                                       Dest& dest) {
  size_t n = 0;
  auto dest_iter = std::ranges::begin(dest);
  const auto dest_end = std::ranges::end(dest);
  while (dest_iter != dest_end) {
    Result<typename T::ValueType, ParseError> parse_result =
        Parse(parser, token_stream);
    if (parse_result.IsError()) {
      if (parse_result.error().kind() == ParseErrorKind::kNoMatch) {
        break;
      }
      return ResultAnd{n, std::move(parse_result).ToError()};
    }

    *dest_iter = std::move(parse_result).ToValue();
    ++dest_iter;
    ++n;
  }
  return {n};
}

class InstructionParser {
 public:
  using ValueType = AnyInstruction;

  friend Result<ValueType, ParseError> Parse(InstructionParser& parser,
                                             TokenStream& token_stream);

 private:
  struct TransientValue {
    ValueType value;
    size_t token_count;
  };

  std::deque<TransientValue> buf_{};
};

}  // namespace bfk

#endif  // BRAINFK_PARSE_H
