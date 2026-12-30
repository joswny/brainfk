/// @file
/// @author Joe Sweeney
/// @date 12/17/26
#ifndef BRAINFK_TOKEN_STREAM_H
#define BRAINFK_TOKEN_STREAM_H

#include <fmt/format.h>
#include <fmt/ranges.h>

#include <deque>
#include <ranges>

#include "brainfk/parser/token.h"

namespace bfk {

class TokenStream {
 public:
  using ConstIterator = std::deque<Token>::const_iterator;

  TokenStream() = default;

  void Enqueue(const Token& token) { tokens_.push_back(token); }

  template <class Range>
    requires std::ranges::input_range<Range> &&
             std::convertible_to<std::ranges::range_value_t<Range>, Token>
  void Enqueue(const Range& range) {
    auto data_iter = std::ranges::begin(range);
    const auto data_end = std::ranges::end(range);
    tokens_.insert(tokens_.end(), data_iter, data_end);
  }

  const Token& Peek() const { return tokens_.back(); }

  template <class Range>
    requires std::ranges::output_range<Range, Token>
  size_t Peek(Range& range) const {
    size_t n = 0;
    auto tokens_iter = tokens_.begin();
    const auto tokens_end = tokens_.end();
    auto dest_iter = std::ranges::begin(range);
    const auto dest_end = std::ranges::end(range);
    while (tokens_iter != tokens_end && dest_iter != dest_end) {
      *dest_iter = *tokens_iter;
      ++tokens_iter;
      ++dest_iter;
    }
    return n;
  }

  Token Dequeue() {
    const Token token = tokens_.front();
    tokens_.pop_front();
    ++position_;
    return token;
  }

  template <class Range>
    requires std::ranges::output_range<Range, Token>
  size_t Dequeue(Range& range) {
    size_t n = 0;
    auto dest_iter = std::ranges::begin(range);
    const auto dest_end = std::ranges::end(range);
    while (dest_iter != dest_end) {
      if (Empty()) {
        break;
      }
      *dest_iter = Dequeue();
      ++dest_iter;
      ++n;
    }
    return n;
  }

  size_t Advance(size_t n) {
    size_t actual_n = std::min(n, size());
    for (int i = 0; i < actual_n; i++) {
      tokens_.pop_front();
    }
    position_ += actual_n;
    return actual_n;
  }

  const Token& At(size_t token_position) const {
    return tokens_.at(token_position);
  }

  bool Empty() const { return tokens_.empty(); }

  friend std::string format_as(const TokenStream& stream) {
    return fmt::format("TokenStream{{.tokens={}, .position={}}}",
                       stream.tokens_, stream.position_);
  }

  size_t size() const { return tokens_.size(); }

  size_t position() const { return position_; }

  ByteSpan byte_span() const {
    return ByteSpan::Bounding(std::views::transform(
        tokens_, [](const Token& token) { return token.span(); }));
  }

  ConstIterator begin() const { return tokens_.begin(); }
  ConstIterator end() const { return tokens_.end(); }

 private:
  std::deque<Token> tokens_;
  size_t position_ = 0;
};

}  // namespace bfk

#endif  // BRAINFK_TOKEN_STREAM_H
