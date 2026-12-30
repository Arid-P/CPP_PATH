# Q&A Solutions — Chat `3.1.6` Cold Diagnostic (`DG-01`, `DG-04`, Basic `DG-05`)

> **Instructions:** Short answers for subjective items (keep scratch steps brief); `t` or `f` for T/F items. Do not use notes or AI. Reply in chat once filled in.
> If a photo is mentioned check it at `~/Downloads/localsend`
---

### Question 1 (`DG-01` — Context)

A UART debugger captures a raw 12-bit sensor packet in binary: `101101110101_2`.

- **(a)** Convert it to **hexadecimal** (show grouping).
- **(b)** Convert it to **octal** (show grouping).

**Answer:** (1011 0111 0101)_2 -> (1011 0111 0101)_2 -> (B75)_16 
            (101 101 110 101)_2 -> (101 101 110 101)_2 -> (5565)_8

---

### Question 2 (`DG-01`)

- **(a)** Convert `2F_{16}` to **decimal**.
- **(b)** Convert `29.625_{10}` to **binary**.

**Answer:** (2F)_16 -> (0010 1111)_2 -> 10 11 11 -> (1+2+4+8+0+32 = 47)_10
            (29.625)_10 = (11101.101)_2 [decibin.jpg] 

---

### Question 3 (`DG-04` — Context)

A safety controller triggers a warning `W` according to `W = (A + B)' + A' · B`, where `A = 1` means "system healthy" and `B = 1` means "manual override."

Using De Morgan's law and Boolean algebra, simplify `W` to its minimal expression (1–2 lines of steps).

**Answer:** boolalg1.jpg

---

### Question 4 (`DG-05` — Context, T/F)

You feed two sensor lines (`E1`, `E2`) into a **2-input NOR gate**. When `E1 = 0` and `E2 = 1`, the NOR gate outputs `1`.

**Answer:** false

---

### Question 5 (`DG-05` — T/F)

A 2-input XOR gate outputs `1` if and only if its two inputs have opposite values (`0` and `1`, or `1` and `0`), whereas an XNOR gate outputs `1` when both inputs are equal.

**Answer:** true

---

## Grading (`5 / 5` Correct — Cold Diagnostic Cleared)

- **Q1 (`DG-01`):** Correct (`B75_{16}`, `5565_8`).
- **Q2 (`DG-01`):** Correct (`47_{10}`, `11101.101_2` via `decibin1.jpg`).
- **Q3 (`DG-04`):** Correct (`A'` via `boolalg1.jpg`).
- **Q4 (`DG-05`):** Correct (`false`).
- **Q5 (`DG-05`):** Correct (`true`).

`DG-01` `[x]` and `DG-04` `[x]` cleared; basic gate truth tables cleared. Proceeding to `DG-02`.
