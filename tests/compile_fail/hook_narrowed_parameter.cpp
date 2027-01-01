// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
// Verifies: REQ-AT25040B-021
/**
 * @file hook_narrowed_parameter.cpp
 * @brief Must NOT compile: a Transfer hook with a narrower length would truncate every transfer, so
 * the port concept rejects it (handbook KB-CPP20-006).
 *
 * EXPECT: SpiPort
 */
#include <cstddef>
#include <cstdint>

#include "at25040b.hpp"

class NarrowPort : public at25040b::SpiInterface<NarrowPort> {
public:
  bool EnsureInitialized() noexcept {
    return true;
  }
  bool Transfer(const uint8_t* tx, uint8_t* rx, uint16_t len) noexcept {
    (void)tx;
    (void)rx;
    return len > 0U;
  }
  void DelayUs(uint32_t us) noexcept {
    (void)us;
  }
};

int main() {
  NarrowPort port;
  at25040b::AT25040B<NarrowPort> eeprom(port);
  return static_cast<int>(eeprom.EnsureInitialized().error);
}
