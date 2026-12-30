/// @file
/// @author Joe Sweeney
/// @date 12/13/26
#ifndef BRAINFK_CHAR_SPAN_H
#define BRAINFK_CHAR_SPAN_H

#include <fmt/format.h>

#include <cstdint>
#include <string>

namespace bfk {

using UBytePosition = uint32_t;
using BytePosition = int32_t;

template <class T>
struct BasicSpanValueTraits {};

/// @brief A position range with an inclusive start and exclusive end.
/// @tparam ValueType_ The type of the position.
template <class ValueType_,
          class ValueTraits_ = BasicSpanValueTraits<ValueType_>>
class BasicSpan {
 public:
  using ValueType = ValueType_;
  using ValueTraits = ValueTraits_;

  constexpr BasicSpan() = default;
  constexpr BasicSpan(const ValueType& position, const ValueType& end)
      : position_(position), end_(end) {}
  constexpr BasicSpan(ValueType&& position, ValueType&& end)
      : position_(position), end_(end) {}

  /// @brief Calculates the bounding span in a range of spans.
  /// @return The bounding span, or default if @p range is empty.
  template <class Range>
    requires std::ranges::range<Range> &&
             std::convertible_to<std::ranges::range_value_t<Range>,
                                 const BasicSpan&>
  static constexpr BasicSpan Bounding(const Range& range) {
    auto range_iter = std::ranges::begin(range);
    const auto range_end = std::ranges::end(range);
    if (range_iter == range_end) {
      return {};
    }

    const auto first_span = static_cast<BasicSpan>(*range_iter);
    ValueType position = first_span.position();
    ValueType end = first_span.end();
    while (range_iter != range_end) {
      const auto& range_value = *range_iter;
      const BasicSpan& span = range_value;
      position = std::min(position, span.position());
      end = std::max(end, span.end());
    }
    return {position, end};
  }

  constexpr bool operator==(const BasicSpan& other) const = default;

  /// @brief Returns true if @p p_position is in range.
  constexpr bool Includes(ValueType p_position) const {
    return p_position >= position() && p_position < end();
  }

  constexpr bool Intersects(const BasicSpan& other) const {
    return Includes(other.position()) || Includes(other.end());
  }

  /// @brief Returns the inclusive starting position.
  constexpr const ValueType& position() const { return position_; }

  /// @brif Sets the inclusive starting position.
  constexpr void set_position(const ValueType& position) {
    position_ = position;
  }

  /// @brief Returns the exclusive end position.
  constexpr const ValueType& end() const { return end_; }

  /// @brief Sets the exclusive end position.
  constexpr void set_end(const ValueType& end) { end_ = end; }

  /// @brief Returns the size.
  constexpr ValueType size() const { return end_ - position_; }

  /// @brief Sets the size.
  constexpr void set_size(const ValueType& size) { end_ = position_ + size; }

 private:
  ValueType position_;
  ValueType end_;
};

template <class ValueType, class ValueTraits>
  requires fmt::formattable<ValueType>
inline auto format_as(const BasicSpan<ValueType, ValueTraits>& span)
    -> std::string {
  return fmt::format("[{}..{}]", span.position(), span.end());
}

struct ByteSpanValueTraits {};

/// @brief A byte position range.
using ByteSpan = BasicSpan<UBytePosition, ByteSpanValueTraits>;

}  // namespace bfk

#endif  // BRAINFK_CHAR_SPAN_H
