# Q&A Solutions — `DG-02` Cold Retest

> **Instructions:** Write `t` or `f` on each `**Answer:**` line. Do not use notes or AI. Reply in chat once filled in.

---

### Retest 1 (`DG-02` — T/F)

On a pure 4-bit processor (with 4-bit registers only), computing `~0b1000 + 1` (`~(-8) + 1`) produces `0000_2` (`0`) unless widened to an 8-bit register to hold `+8`.

**Answer:** false

---

### Retest 2 (`DG-02` — T/F)

In C++ (`g++ -std=c++20 -fsanitize=undefined`), evaluating `-t` on `std::int8_t t{-128};` triggers a UBSan signed-overflow runtime error because `+128` exceeds `INT8_MAX` (`127`).

**Answer:**  false

---

## Grading (`2 / 2` Correct — `DG-02 [x]` Cleared)

- **Retest 1:** Correct (`false` — `~1000_2 + 1 = 0111_2 + 1 = 1000_2` (`-8`) in 4-bit modulo-$2^4$ arithmetic without widening).
- **Retest 2:** Correct (`false` — unary `-` promotes `std::int8_t` to 32-bit `int`, where `+128` fits; `-INT32_MIN` on `int32_t` is what triggers UBSan).

All `8 / 8` Chat `3.1.6` atoms (`DG-01..06`, `SIM-01`, `EM-01`) are `[x]` cleared.
