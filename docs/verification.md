# Verification

**Requirements traced to host tests; not verified on hardware; not certified.**

Each requirement of this component, and the host tests that verify it. This page shows the links
only. The results are in the `traceability` artifact of each CI run, read from that run.

This page is generated from `docs/requirements.yml` and the tags in the tests; do not edit it.

| Count | |
| --- | --- |
| Requirements | 21 |
| Approved by a person | 0 of 21 |
| Safety requirements | 14 |
| With at least one linked test | 21 |
| Verified on hardware | 0 of 21 (not run) |

A link is a claim that the test proves the requirement; a reviewer decides whether it does. The host
tests run against a model written from the datasheet, so a pass says nothing about a real chip.

## Matrix

| Requirement | Linked tests | Hardware |
| --- | --- | --- |
| [REQ-AT25040B-001](#req-at25040b-001) | 2 | not run |
| [REQ-AT25040B-002](#req-at25040b-002) | 2 | not run |
| [REQ-AT25040B-003](#req-at25040b-003) | 2 | not run |
| [REQ-AT25040B-004](#req-at25040b-004) | 2 | not run |
| [REQ-AT25040B-005](#req-at25040b-005) | 1 | not run |
| [REQ-AT25040B-006](#req-at25040b-006) | 3 | not run |
| [REQ-AT25040B-007](#req-at25040b-007) | 6 | not run |
| [REQ-AT25040B-008](#req-at25040b-008) | 2 | not run |
| [REQ-AT25040B-009](#req-at25040b-009) | 3 | not run |
| [REQ-AT25040B-010](#req-at25040b-010) | 3 | not run |
| [REQ-AT25040B-011](#req-at25040b-011) | 2 | not run |
| [REQ-AT25040B-012](#req-at25040b-012) | 2 | not run |
| [REQ-AT25040B-013](#req-at25040b-013) | 2 | not run |
| [REQ-AT25040B-014](#req-at25040b-014) | 3 | not run |
| [REQ-AT25040B-015](#req-at25040b-015) | 1 | not run |
| [REQ-AT25040B-016](#req-at25040b-016) | 2 | not run |
| [REQ-AT25040B-017](#req-at25040b-017) | 4 | not run |
| [REQ-AT25040B-018](#req-at25040b-018) | 3 | not run |
| [REQ-AT25040B-019](#req-at25040b-019) | 3 | not run |
| [REQ-AT25040B-020](#req-at25040b-020) | 5 | not run |
| [REQ-AT25040B-021](#req-at25040b-021) | 10 | not run |

## Start and stop

### REQ-AT25040B-001

The constructor does no I/O, and before a successful `EnsureInitialized()`, and after `Deinitialize()`, every call
that touches the chip returns `NotInitialized` and sends nothing.

- **Status:** proposed, version 1
- **Source:** Design decision (Kokeb Labs driver standard)
- **Safety requirement.** If it fails: The bus is driven, or the memory written, before the application started the
  chip.
- **Code:** `src/at25040b.ipp`

Tests:

- Deinitialize sends WRDI, parks WP and a later start probes again (`tests/test_at25040b.cpp`)
- The constructor does no I/O and every call before the start returns NotInitialized (`tests/test_at25040b.cpp`)

### REQ-AT25040B-002

An invalid `Config` returns `InvalidArgument` with no port call, from `EnsureInitialized()` and from
`ApplyConfig()`, which then keeps the old one.

- **Status:** proposed, version 1
- **Source:** Design decision (Kokeb Labs driver standard)

Tests:

- An invalid Config fails the start with no I/O (`tests/test_at25040b.cpp`)
- ApplyConfig stores without I/O, before and after the start, and checks the Config (`tests/test_at25040b.cpp`)

### REQ-AT25040B-003

A failed start leaves the driver uninitialised and the next `EnsureInitialized()` starts again. After a successful
one it returns `Ok` with no I/O.

- **Status:** proposed, version 1
- **Source:** Design decision (Kokeb Labs driver standard)

Tests:

- A failed start leaves the driver uninitialised and the next call starts again (`tests/test_at25040b.cpp`)
- EnsureInitialized runs the identity check once, then returns Ok with no I/O (`tests/test_at25040b.cpp`)

### REQ-AT25040B-004

`EnsureInitialized()` never sends WRITE or WRSR, and leaves the write enable latch clear and WP parked.

- **Status:** proposed, version 1
- **Source:** Atmel-8707 F, 6 (Write Enable), p. 8; design decision
- **Safety requirement.** If it fails: Starting the driver changes stored data or leaves the part open to a stray
  write.
- **Code:** `src/at25040b.ipp`

Tests:

- EnsureInitialized runs the identity check once, then returns Ok with no I/O (`tests/test_at25040b.cpp`)
- The latch left set by an earlier WREN does not fail the identity check (`tests/test_at25040b.cpp`)

### REQ-AT25040B-005

A write cycle that still runs at start-up (the MCU reset during a write) is waited for, up to `write_timeout_us`.

- **Status:** proposed, version 1
- **Source:** Atmel-8707 F, 6 (Tables 6-2 and 6-3), p. 8

Tests:

- A write cycle left running by an MCU reset is waited for at start-up (`tests/test_at25040b.cpp`)

## Identity check

### REQ-AT25040B-006

A MISO line that nothing drives (status 0xFF throughout) fails the start with `NoDevice`.

- **Status:** proposed, version 1
- **Source:** Atmel-8707 F, 6 (Table 6-3), p. 8; design decision (the part has no ID register)
- **Safety requirement.** If it fails: A missing module is accepted.
- **Code:** `src/at25040b.ipp`

Tests:

- HOLD strapped to CS (section 5) makes the status read 0xFF: NoDevice (`tests/test_at25040b.cpp`)
- MISO floating high (module unplugged) is NoDevice after the write cycle timeout (`tests/test_at25040b.cpp`)
- MISO floating high from the WREN on, after two idle reads, is NoDevice (`tests/test_at25040b.cpp`)

### REQ-AT25040B-007

With `check_write_enable` (the default), a start succeeds only if the write enable latch follows WREN and WRDI; a
stuck, echoing or noisy line, or WP held low, fails it.

- **Status:** proposed, version 1
- **Source:** Atmel-8707 F, 6 (Write Enable; Table 6-2), p. 8
- **Safety requirement.** If it fails: A dead or miswired line is accepted as a memory and its level is read as
  data.
- **Code:** `src/at25040b.ipp`

Tests:

- A latch left set that WRDI cannot clear fails the start (`tests/test_at25040b.cpp`)
- A latch left set with WP held low still fails the toggle (fuzzer finding) (`tests/test_at25040b.cpp`)
- MISO stuck low (an idle-looking 0x00) fails the write enable toggle (`tests/test_at25040b.cpp`)
- MOSI echoed on MISO reads status 0x05 and is DeviceIdMismatch (`tests/test_at25040b.cpp`)
- Random noise on MISO never passes the identity check (`tests/test_at25040b.cpp`)
- WP tied low fails the toggle; check\_write\_enable = false starts it read-only (`tests/test_at25040b.cpp`)

### REQ-AT25040B-008

With `check_write_enable = false`, the start instead reads the first 8 bytes twice and returns `BusNoise` if they
differ. It does not detect MISO stuck low.

- **Status:** proposed, version 1
- **Source:** Design decision (boards with WP tied low)

Tests:

- MISO stuck low passes the fallback check: the documented gap of check\_write\_enable (`tests/test_at25040b.cpp`)
- Random noise passes the fallback check only if eight bytes repeat, which they do not (`tests/test_at25040b.cpp`)

## Reading

### REQ-AT25040B-009

`Read()` returns the bytes of the requested range of the selected part, with address bit 8 in the opcode above 0xFF.

- **Status:** proposed, version 1
- **Source:** Atmel-8707 F, 6 (Table 6-1; Read Sequence), pp. 8-9
- **Safety requirement.** If it fails: Bytes of another address are returned as the requested ones.
- **Code:** `src/at25040b.ipp`

Tests:

- A port that leaves rx unwritten never returns an earlier transfer's bytes (`tests/test_at25040b.cpp`)
- A whole-array image: 512 bytes from address 0, then read back whole (`tests/test_at25040b.cpp`)
- Read returns the array, in chunks of kReadChunkBytes, A8 set above 0xFF (`tests/test_at25040b.cpp`)

### REQ-AT25040B-010

An empty or out-of-range request, or an unknown `Verify` value, returns `InvalidArgument` and sends nothing, for
`Read()` and `Write()`.

- **Status:** proposed, version 1
- **Source:** Atmel-8707 F, Description (array sizes), p. 1; design decision
- **Safety requirement.** If it fails: An address wraps inside the chip and other data is read or overwritten.
- **Code:** `src/at25040b.ipp`

Tests:

- A default Write does not read the stuck cell back; an invalid Verify sends nothing (`tests/test_at25040b.cpp`)
- Read refuses an empty or out-of-range request, with no I/O (`tests/test_at25040b.cpp`)
- Write refuses an empty or out-of-range request, with no I/O (`tests/test_at25040b.cpp`)

### REQ-AT25040B-011

`Read()` and `Write()` wait for a running write cycle before they access the array; an idle status counts only when
a second status read agrees.

- **Status:** proposed, version 1
- **Source:** Atmel-8707 F, 6 (Table 6-3; Write Sequence), pp. 8-9
- **Safety requirement.** If it fails: The busy chip ignores the instruction and the caller takes floating levels as
  data.
- **Code:** `src/at25040b.ipp`

Tests:

- A read during a write cycle waits for it (`tests/test_at25040b.cpp`)
- One status read that looks idle during a write cycle does not start a read (fuzzer) (`tests/test_at25040b.cpp`)

### REQ-AT25040B-012

With `Verify::ReadBack`, `Read()` reads every chunk twice and returns `BusNoise` on a difference; a failed `Read()`
leaves the buffer zeroed.

- **Status:** proposed, version 1
- **Source:** Design decision
- **Safety requirement.** If it fails: Corrupted or partial bytes are used as stored data.
- **Code:** `src/at25040b.ipp`

Tests:

- Read with Verify::ReadBack reads each chunk twice (`tests/test_at25040b.cpp`)
- With Verify::ReadBack, noise on one read of a chunk is BusNoise, the buffer zeroed (`tests/test_at25040b.cpp`)

## Writing

### REQ-AT25040B-013

`Write()` never sends a WRITE that crosses an 8-byte page, changes no byte outside the requested range, and returns
`Ok` only after the last write cycle has ended.

- **Status:** proposed, version 1
- **Source:** Atmel-8707 F, 6 (Write Sequence), p. 9 (the address wraps in the page)
- **Safety requirement.** If it fails: The page wrap overwrites other bytes.
- **Code:** `src/at25040b.ipp`

Tests:

- Write splits at page boundaries, waits each cycle and, with ReadBack, reads back (`tests/test_at25040b.cpp`)
- Writes on the smaller parts never set A8 and stay in their array (`tests/test_at25040b.cpp`)

### REQ-AT25040B-014

A write the chip did not carry out is an error: WEN not set after WREN is `WriteProtected`, WEN still set after the
cycle is `WriteMismatch`.

- **Status:** proposed, version 1
- **Source:** Atmel-8707 F, 6 (Write Enable; Write Sequence), pp. 8-9
- **Safety requirement.** If it fails: A write that never happened is reported as stored.
- **Code:** `src/at25040b.ipp`

Tests:

- A WRITE the chip silently ignored is WriteMismatch, even without ReadBack (`tests/test_at25040b.cpp`)
- A transfer lost on its way to the chip never yields a wrong Ok from a write (`tests/test_bus_faults.cpp`)
- WP that does not rise (hook ignored on the board) is WriteProtected, WP parked (`tests/test_at25040b.cpp`)

### REQ-AT25040B-015

With `Verify::ReadBack`, `Write()` returns `WriteMismatch` at the first page whose read-back differs and sends no
further page.

- **Status:** proposed, version 1
- **Source:** Design decision
- **Safety requirement.** If it fails: A worn or disturbed cell is reported as written.
- **Code:** `src/at25040b.ipp`

Tests:

- A cell that does not take its value is WriteMismatch with Verify::ReadBack (`tests/test_at25040b.cpp`)

### REQ-AT25040B-016

A write cycle that does not end within `write_timeout_us` returns `Timeout`.

- **Status:** proposed, version 1
- **Source:** Atmel-8707 F, 4.3 (write cycle time), p. 5

Tests:

- A WRSR cycle that never ends is Timeout (`tests/test_at25040b.cpp`)
- A write cycle that never ends is Timeout, WP parked (`tests/test_at25040b.cpp`)

## Protection

### REQ-AT25040B-017

WP is released only during a write, a protection change and the identity check, and is parked low afterwards, on
success and on failure; after a failed step the driver sends WRDI.

- **Status:** proposed, version 1
- **Source:** Atmel-8707 F, 5 (WP pin), p. 6; design decision
- **Safety requirement.** If it fails: The part stays writable and a bus glitch changes stored data.
- **Code:** `src/at25040b.ipp`

Tests:

- A WRITE the chip silently ignored is WriteMismatch, even without ReadBack (`tests/test_at25040b.cpp`)
- A write cycle that never ends is Timeout, WP parked (`tests/test_at25040b.cpp`)
- Every transfer and pin write of every write can fail and is reported as Bus or Pin (`tests/test_bus_faults.cpp`)
- Write splits at page boundaries, waits each cycle and, with ReadBack, reads back (`tests/test_at25040b.cpp`)

### REQ-AT25040B-018

A write that touches the block-protected part returns `BlockProtected` after status reads only: no WREN, no WRITE,
WP not released.

- **Status:** proposed, version 1
- **Source:** Atmel-8707 F, 6 (Write Status Register, Table 6-4), p. 9

Tests:

- A write into the protected part is refused before WREN, WP never released (`tests/test_at25040b.cpp`)
- Validate, CapacityBytes and ProtectedFrom follow Table 6-4 (`tests/test_at25040b.cpp`)
- With the whole array protected every write is refused (`tests/test_at25040b.cpp`)

### REQ-AT25040B-019

`SetBlockProtection()` is the only call that sends WRSR, only when the level differs, and returns `Ok` only when
BP1:BP0 read back as requested.

- **Status:** proposed, version 1
- **Source:** Atmel-8707 F, 6 (Write Status Register, Table 6-4), p. 9
- **Safety requirement.** If it fails: The caller believes a region is protected when it is not, or a non-volatile
  setting changes unasked.
- **Code:** `src/at25040b.ipp`

Tests:

- SetBlockProtection refuses a value that is not a level, with no I/O (`tests/test_at25040b.cpp`)
- SetBlockProtection with WP low is WriteProtected; a WRSR that does not take is WriteMismatch
  (`tests/test_at25040b.cpp`)
- SetBlockProtection writes BP1:BP0 with one write cycle and reads it back (`tests/test_at25040b.cpp`)

## Errors and port

### REQ-AT25040B-020

Every failed port transfer is returned as `Bus` and every failed WP pin write as `Pin`, which wins when both fail.
The driver never retries.

- **Status:** proposed, version 1
- **Source:** Design decision (Kokeb Labs driver standard)
- **Safety requirement.** If it fails: A failed transfer is taken as a successful read or write.
- **Code:** `src/at25040b.ipp`

Tests:

- A failed step and a failed park together report Pin: WP may be left released (`tests/test_at25040b.cpp`)
- A failing WP hook is Pin: release refused, or park refused after a good write (`tests/test_at25040b.cpp`)
- Every transfer and pin write of EnsureInitialized can fail: Bus or Pin (`tests/test_bus_faults.cpp`)
- Every transfer and pin write of every write can fail and is reported as Bus or Pin (`tests/test_bus_faults.cpp`)
- Every transfer of every read can fail and is reported as Bus (`tests/test_bus_faults.cpp`)

### REQ-AT25040B-021

A port that lacks a required hook, or has a hook with the wrong signature or without `noexcept`, does not compile.
The WP and log hooks are optional.

- **Status:** proposed, version 1
- **Source:** Design decision (Kokeb Labs driver standard)

Tests:

- A port without the WP hook writes when the board ties WP high (`tests/test_at25040b.cpp`)
- compile\_fail\_delay\_us\_narrowed (`tests/compile_fail/delay_us_narrowed.cpp`)
- compile\_fail\_delay\_us\_wrong\_parameters (`tests/compile_fail/delay_us_wrong_parameters.cpp`)
- compile\_fail\_gpio\_set\_returns\_void (`tests/compile_fail/gpio_set_returns_void.cpp`)
- compile\_fail\_gpio\_set\_wrong\_parameters (`tests/compile_fail/gpio_set_wrong_parameters.cpp`)
- compile\_fail\_hook\_narrowed\_parameter (`tests/compile_fail/hook_narrowed_parameter.cpp`)
- compile\_fail\_hook\_not\_noexcept (`tests/compile_fail/hook_not_noexcept.cpp`)
- compile\_fail\_log\_wrong\_parameters (`tests/compile_fail/log_wrong_parameters.cpp`)
- compile\_fail\_not\_a\_port (`tests/compile_fail/not_a_port.cpp`)
- compile\_fail\_port\_without\_delay (`tests/compile_fail/port_without_delay.cpp`)
