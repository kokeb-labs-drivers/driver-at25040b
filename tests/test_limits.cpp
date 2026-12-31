// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
/**
 * @file test_limits.cpp
 * @brief Both sides of every limit the driver states: the supply range, the transfer sizes, the
 * write timeout and the last address of the part.
 */
#include <array>
#include <cstdint>
#include <span>

#include "at25040b.hpp"
#include "mock_at25040b_bus.hpp"
#include "test_harness.hpp"

using at25040b::Config;
using at25040b::Error;
using at25040b::Verify;
using at25040b_test::MinimalPort;

namespace {

/// Every timing limit is zero.
constexpr bool NoLimits(const at25040b::BusTiming& t) {
  return (t.min_supply_mv == 0U) && (t.max_clock_hz == 0U) && (t.min_cs_high_ns == 0U) &&
         (t.cs_setup_ns == 0U) && (t.cs_hold_ns == 0U) && (t.data_setup_ns == 0U) &&
         (t.data_hold_ns == 0U);
}

// 1.8 V to 5.5 V, both ends included (Table 4-3).
static_assert(NoLimits(at25040b::BusTimingAt(1799U)));
static_assert(at25040b::BusTimingAt(1800U).max_clock_hz == 5'000'000U);
static_assert(at25040b::BusTimingAt(5500U).max_clock_hz == 20'000'000U);
static_assert(NoLimits(at25040b::BusTimingAt(5501U)));
static_assert(NoLimits(at25040b::BusTiming{}), "a timing never filled in allows nothing");

static_assert(at25040b::kMsbFirst, "the port must send the most significant bit first");

// A fixed-size transfer compiles for 1 byte up to the limit, and only then.
static_assert(!at25040b::detail::ReadSize<0U>);
static_assert(at25040b::detail::ReadSize<1U>);
static_assert(at25040b::detail::ReadSize<at25040b::kReadChunkBytes>);
static_assert(!at25040b::detail::ReadSize<at25040b::kReadChunkBytes + 1U>);
static_assert(!at25040b::detail::WriteSize<0U>);
static_assert(at25040b::detail::WriteSize<1U>);
static_assert(at25040b::detail::WriteSize<at25040b::kPageSizeBytes>);
static_assert(!at25040b::detail::WriteSize<at25040b::kPageSizeBytes + 1U>);

template <std::size_t N>
concept FixedWriteCompiles =
    requires(at25040b::detail::EepromBus<MinimalPort>& bus, std::span<const uint8_t, N> data) {
      bus.Write(uint16_t{}, data);
    };
static_assert(FixedWriteCompiles<1U>);
static_assert(FixedWriteCompiles<at25040b::kPageSizeBytes>);
static_assert(!FixedWriteCompiles<at25040b::kPageSizeBytes + 1U>);

constexpr Error ValidateTimeout(uint32_t us) {
  Config c{};
  c.write_timeout_us = us;
  return at25040b::Validate(c);
}
static_assert(ValidateTimeout(at25040b::kWriteCycleMaxUs - 1U) == Error::InvalidArgument);
static_assert(ValidateTimeout(at25040b::kWriteCycleMaxUs) == Error::Ok);
static_assert(ValidateTimeout(at25040b::kWriteTimeoutMaxUs) == Error::Ok);
static_assert(ValidateTimeout(at25040b::kWriteTimeoutMaxUs + 1U) == Error::InvalidArgument);
static_assert(Config{}.write_timeout_us == 10'000U, "twice the longest write cycle");

} // namespace

TEST_CASE("The last byte of the part can be written and read back") {
  MinimalPort port;
  at25040b::AT25040B<MinimalPort> e(port);
  REQUIRE(e.EnsureInitialized().ok());
  const std::array<uint8_t, 1> data{0x5AU};
  CHECK_EQ(e.Write(511U, data, Verify::ReadBack).error, Error::Ok);
  CHECK_EQ(port.state.chip.memory[511], 0x5AU);
  std::array<uint8_t, 1> back{};
  CHECK_EQ(e.Read(511U, back).error, Error::Ok);
  CHECK_EQ(back[0], 0x5AU);
}
