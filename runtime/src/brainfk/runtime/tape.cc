/// @file
/// @author Joe Sweeney
/// @date 9/2/26
#include "brainfk/runtime/tape.h"

#include <cstdlib>
#include <span>

namespace bfk {

auto format_as(const TapeCell& cell) -> std::string {
  return fmt::format("TapeCell{{{}}}", cell.data());
}

void Tape::Reserve(BfkUIntPtr size) {}

BfkByte Tape::ReadByte(BfkUIntPtr addr) const {
  const auto [idx, cell_idx] = ResolveAddress(addr);

  BfkByte result;
  const auto cell_data = cell(idx).data();
  memcpy(&result, &cell_data[cell_idx], sizeof(result));
  return result;
}

BfkInt Tape::ReadInt(BfkUIntPtr addr) const {
  const auto [idx, cell_idx] = ResolveAddress(addr);

  BfkInt result;
  const auto cell_data = cell(idx).data();
  memcpy(&result, &cell_data[cell_idx], sizeof(result));
  return result;
}

BfkLong Tape::ReadLong(BfkUIntPtr addr) const {
  const auto [idx, cell_idx] = ResolveAddress(addr);

  BfkLong result;
  const auto cell_data = cell(idx).data();
  memcpy(&result, &cell_data[cell_idx], sizeof(result));
  return result;
}

BfkULong Tape::ReadULong(BfkUIntPtr addr) const {
  const auto [idx, cell_idx] = ResolveAddress(addr);

  BfkULong result;
  const auto cell_data = cell(idx).data();
  memcpy(&result, &cell_data[cell_idx], sizeof(result));
  return result;
}

void Tape::Write(BfkUIntPtr addr, BfkByte value) {
  const auto [idx, cell_idx] = ResolveAddress(addr);

  auto cell_data = cell(idx).data();
  cell_data[cell_idx] = value;
  TapeCell new_cell{};
  new_cell.set_data(cell_data);

  set_cell(cell_idx, new_cell);
}

void Tape::Write(BfkUIntPtr addr, BfkInt value) {
  const auto [idx, cell_idx] = ResolveAddress(addr);

  auto cell_data = cell(idx).data();
  memcpy(&cell_data[cell_idx], &value, sizeof(value));
  TapeCell new_cell{};
  new_cell.set_data(cell_data);

  set_cell(cell_idx, new_cell);
}

void Tape::Write(BfkUIntPtr addr, BfkLong value) {
  const auto [idx, cell_idx] = ResolveAddress(addr);

  auto cell_data = cell(idx).data();
  memcpy(&cell_data[cell_idx], &value, sizeof(value));
  TapeCell new_cell{};
  new_cell.set_data(cell_data);

  set_cell(cell_idx, new_cell);
}

void Tape::Write(BfkUIntPtr addr, BfkULong value) {
  const auto [idx, cell_idx] = ResolveAddress(addr);

  auto cell_data = cell(idx).data();
  memcpy(&cell_data[cell_idx], &value, sizeof(value));
  TapeCell new_cell{};
  new_cell.set_data(cell_data);

  set_cell(cell_idx, new_cell);
}

void Tape::Write(BfkUIntPtr addr, const BfkValue& value) {
  switch (value.type()) {
    case BfkValueType::kByte:
      Write(addr, value.GetByte());
      break;
    case BfkValueType::kInt:
      Write(addr, value.GetInt());
      break;
    case BfkValueType::kLong:
      Write(addr, value.GetLong());
      break;
    case BfkValueType::kULong:
      Write(addr, value.GetULong());
      break;
    default:
      BFK_UNREACHABLE;
  }
}

void Tape::Clear() {
  cells_.clear();
  set_position(0);
}

std::tuple<size_t, size_t> Tape::ResolveAddress(BfkUIntPtr addr) {
  const auto [quot, rem] =
      div(static_cast<long>(addr), static_cast<long>(TapeCell::kAlign));
  return {quot, rem};
}

const TapeCell& Tape::cell(size_t index) const { return cells_[index]; }

void Tape::set_cell(size_t index, const TapeCell& cell) {
  cells_[index] = cell;
}

}  // namespace bfk