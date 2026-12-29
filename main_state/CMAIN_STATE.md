# CMAIN Master Rolling State

**File Version:** 1.0  
**Last Updated:** 2026-12-30  
**Owner:** `cmain` (Phase 3 Planner / Auditor)  
**Standard:** Governed by `~/Programing-Workspace/Journey_Docs/PLANNER_CHARTER.md` and `Journey_Docs/00_START_HERE_MASTER.md` §2.

---

## 1. Track Architecture & Current Pointer

- **Current Track Pointer:** Phase 3, Block 1 C++ Atoms **✅ COMPLETE (`Chat 3.1.5` Complete — `14/14` C++ atoms `[x]`)**.
- **Chats Completed:** Chat 1 (`P3-1`–`P3-2`), Chat 2 (`P3-3`–`P3-4`), Chat 3 (`P3-5`), Chat 4 (`3.1` closure), **Chat 5 / `3.1.5` (`CPP-12` `8/8`, `CPP-13` `8/8`, `CPP-08B` `9/9`; `6.6 h` [range `6.5–6.75 h`])**.
- **Active Next (`3.1.6`):** `DG-01..06`, `EM-01`, `SIM-01`, `SD-01`, `Build 1` (`Makefile` deferred to Block 2 `CPP-23`).
- **Logged Student Hours:** **24.1 hrs** total [range `24.0–24.25 hrs`] (Chat 1: `2.0 h`, Chat 2: `4.0 h`, Chat 3: `2.0 h`, Chat 4: `9.5 h`, `3.1.5`: `6.6 h` [range `6.5–6.75 h`]).

---

## 2. Atoms Status & Evidence Ledger

| Atom ID | Description | Status | Evidence / Notes |
| :--- | :--- | :--- | :--- |
| **CPP-01** | Toolchain (preprocess, compile, assemble, link; `g++ -c`) | `[x]` Verified | Manual link verified, Q&A 7/7, 0 warnings. |
| **CPP-02** | Structure (`main()`, statements, `#include`, `cin`/`cout`) | `[x]` Verified | Cold-write sum passed, Q&A 7/7. |
| **CPP-03** | Variables, brace init `{}` (narrowing caught), naming | `[x]` Verified | Verification 7/7, types demo. |
| **CPP-04** | Types (`bool`, `char`, `int`, fixed-width `<cstdint>`, overflow) | `[x]` Verified | Fixed p12/p02/p09 (`02e097c`) + `2/2` retest verified in `qna_and_verification_bank.md`. |
| **CPP-05** | Constants (`const` runtime vs `constexpr` compile-time) | `[x]` Verified | Verification 7/7. |
| **CPP-06** | Operators (truncating `/`, dividend `%`, `++x` vs `x++`, precedence) | `[x]` Verified | Verification 7/7, modulo formula. |
| **CPP-07** | Control flow (`if`, `switch` fallthrough, loops, `break`/`continue`) | `[x]` Verified | Verification 7/7, ports p12/p02/p09 built. |
| **CPP-08** | Functions — single-file (declaration/definition, pass-by-value) | `[x]` Verified | `P3-5` (`dc68ce8`), `7/7` gate, `p13_factorial_permutations.cpp`. |
| **CPP-09** | Scope & lifetime (local, global, shadowing `-Wshadow`, `static` locals) | `[x]` Verified | `3.1` (`3e6077d`), `5/7` → `2/2` cold retest + `r.cpp` cold-write. |
| **CPP-10** | Arrays (C-style UB, `std::array`, `std::vector`, value range-`for`) | `[x]` Verified | `3.1` (`a857a5a`/`3e6077d`), `8/8` first pass, ports `p14` & `p06`. |
| **CPP-11** | Strings (`std::string` ops, `getline`+`\n` trap, C-string `\0`) | `[x]` Verified | `3.1` (`a857a5a`/`3e6077d`), `5/5` first pass, port `p18`, `r.cpp`. |
| **CPP-12** | File I/O with `<fstream>` | `[x]` Verified | `3.1.5` (`a830d12`/`c61ea46`), `file_stats_summary.cpp`, `8/8` first pass. |
| **CPP-13** | Debug basics (`-Wall -Wextra -Wshadow`, ASan/UBSan, `gdb`) | `[x]` Verified | `3.1.5` (`c61ea46`), `r.cpp` bug hunt + screencast proof, `8/8` first pass. |
| **CPP-08B** | Modules & Separate Build (`.h`/`.hpp`/`.cpp`, `-c`, ODR, include guards) — *slot #14* | `[x]` Verified | `3.1.5` (`block_1/src/ops_demo/`, `9/9` first pass; `Makefile` deferred to Block 2 `CPP-23`). |

*Note: Pass-by-reference (`&`, `const &`) belongs strictly to Block 2 (`CPP-14`).*

---

## 3. Verified Defects in Ported Code (Chat 3 Fix List)

Real runs under `g++ -std=c++20 -fsanitize=undefined -g` verified these exact failures:

1. **`block_1/src/p12_gcd_lcm.cpp`**:
   - `(100000, 100000)` $\implies$ runtime error: signed integer overflow ($10^{10} > 2.14 \times 10^9$). Output is `14100` instead of `100000`.
   - `(0, 0)` $\implies$ runtime error: division by zero, crashes with SIGFPE core dump.
   - `(-4, 6)` $\implies$ returns GCD 6, LCM -4 (silent drop of input validation present in Python original).
2. **`block_1/src/p02_prime_check.cpp`**:
   - `2147483647` (prime) $\implies$ runtime error: signed integer overflow `46341 * 46341`. Reports "composite".
   - `is_prime(0)`, `is_prime(1)`, `is_prime(-5)` $\implies$ return `1` (true) when invoked directly because boundary checks were isolated in `main()`.
3. **`block_1/src/p09_fibonacci_series.cpp`**:
   - `first_n_terms(48)` $\implies$ runtime error: signed integer overflow on term 47 ($1836311903 + 1134903170$). Term 48 prints `-1323752223`.
   - `terms_upto_m(2147483647)` $\implies$ infinite loop / UB.

*Auditor rule: The learner writes all fixes by hand.*

---

## 4. Sub-Chat Roster & Context Boundaries

- **Chat 1 of 4 (3.1.1):** P3-1 & P3-2. Completed (2.0 h).
- **Chat 2 of 4 (3.1.2):** P3-3 & P3-4. Completed (4.0 h).
- **Chat 3 of 4 (3.1.3):** Completed `P3-5` (`dc68ce8`), fixed `p09` + `p13` (`b6c4994`), parked `CPP-08B` (`fdef13c`) (`2.0 h`).
- **Chat 4 of 4 (3.1.4):** Completed `3.1` (`CPP-09`, `CPP-10`, `CPP-11`, `p14`, `p06`, `p18`, `r.cpp` cold-write, `18/20 + 2/2` retest; `9.5 h` in `a857a5a`/`3e6077d`).
- **Chat 5 (`3.1.5`):** Completed `CPP-12` (`file_stats_summary.cpp`, `8/8`), `CPP-13` (ASan vs UBSan + `gdb` hunt w/ screencast proof, `8/8`), and `CPP-08B` (Mike Shah videos + `ops_demo/` separate compile/link + guard proofs, `9/9`; `6.6 h` [range `6.5–6.75 h`], `Makefile` deferred to Block 2 `CPP-23`).
- **Next Chat (`3.1.6`):** `DG-01..06`, `EM-01`, `SIM-01`, `SD-01`, `Build 1`.

---

## 5. Decision Log (Phase 3)

- **D-P3-01:** Workspace restructured into modular blocks (`block_1/src/`, `block_1/notes/`, `block_1/python_reference/`). Compiled binaries gitignored.
- **D-P3-02:** AI coordination files centralized in `ai_logs_nrest/` (`SESSION_STATE.md`, `CPP_TRACK_CONTEXT.md`, `qna_and_verification_bank.md`, `report/`).
- **D-P3-03:** Pass-by-reference confirmed locked to Block 2 (CPP-14); P3-5 restricted to pass-by-value.
- **D-P3-04:** `main_state/CMAIN_STATE.md` established as the single rolling state handover document for CMAIN.
- **D-P3-05 (`2026-12-28`, `D41`):** `3.1` closed (`CPP-01`..`CPP-11` `[x]`, `17.5 h`, `3e6077d`); `CPP-08B` deferred to end of Block 1 (`p06` `20.5` vs `20.50` fixed precision deferred by learner).
- **D-P3-06 (`2026-12-28`):** `3.1.5` Part 1 cleared (`CPP-12` `8/8`, `CPP-13` `8/8`, `5.0 h`, `89269b5`); `CPP-08B` next via external source + cold-write/gate verification.
- **D-P3-07 (`2026-12-30`):** `3.1.5` closed (`CPP-08B` `[x]` with `ops_demo/` + `9/9` first pass; `1.5–1.75 h` [`1.6 h` midpoint], cumulative `24.1 h`). `Makefile` dropped from `CPP-08B` and deferred to Block 2 (`CPP-23`). All `14/14` Block 1 C++ atoms complete (`3.1.6` `DG-*` / `Build 1` next).
