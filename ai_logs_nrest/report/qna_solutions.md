# Q&A Solutions — `3.1.7` (`SD-01` + `Build 1`) Verification Gate

> **Instructions:** For T/F items, write `t` or `f` on each `**Answer:**` line. For short-answer items, write `1–2` crisp lines. Do not use notes or AI. Reply in chat once filled in.

---

### Question 1 (`SD-01` — T/F)

In `SD-01`, left-padding a shorter `2`-bit operand like `"11"` with `'0'`s up to `4` bits (`"0011"`) preserves its **signed** two's-complement value, so `add_binary("0101", "11", false)` computes `5 + (-1) = 4`.

**Answer:** false

---

### Question 2 (`SD-01` — T/F)

Because `add_binary` uses `std::size_t i{n - 1}` in a `while (true)` loop that stops via `if (i == 0) { ... break; }`, calling `add_binary("", "", false)` directly would still terminate cleanly after `0` iterations with `num == ""`.

**Answer:** fasle 

---

### Question 3 (`Build 1` — T/F)

In `binary_adder.cpp`, `add_binary` returns `std::array<std::string, 3>`, so its extra space complexity is $O(1)$ regardless of input bit length $n$.

**Answer:** false

---

### Question 4 (`Build 1` — T/F)

In an interactive terminal, replacing `std::getline(std::cin >> std::ws, inp)` with `std::getline(std::cin, inp)` followed by `strip(inp)` is necessary for optional `Cin` because `std::ws` skips bare `Enter` (`'\n'`) and keeps waiting for non-whitespace input.

**Answer:** true

---

### Question 5 (`Build 1` — T/F)

Validating only that every character in `inp` is in `{'0', '1', 'b'}` with `inp[0] == '0'` and `inp[1] == 'b'` is sufficient to make `inp.substr(2)` safe and valid for `add_binary`, with no need to check `b_count == 1` or `inp.substr(2).empty()`.

**Answer:** false

---

### Question 6 (`Build 1` + `SIM1.cv` Parity — Short Answer)

Suppose `A = "0101"`, `B = "1100"`, and `Cin = 1` (`5 + ~3 + 1`).
(a) What exact `Sum`, `C4`, and `V` do both `binary_adder.cpp` and `block_1/SIM1.cv` output?
(b) Why is `C4 = 1` here **not** a signed error? (1 line)

**Answer:** Sum = 0010 C4 = 1, V = 0, In this particular situation, C4 is not a sign error because C4 shows the output or the extra carry that is produced on the most significant bits addition from both the numbers. Moreover, the whole number we get or the bit set we get after the addition is an unsigned. It does not contain qualities of a signed or unsigned. It is a general one. Now depending upon the data type, whether it is for signed or unsigned, it will be useful. And if the numbers are signed, then the most significant bit of both of them if it is 1 1 only then it can produce 1 0 if there is no carry from the second digit So this tells that even though we are adding both negative numbers as the most significant negative digit. So we get a negative number but only the zero remains out of the one zero so the number becomes positive so we need to show that only when the extra carry and the result of the most significant additions both of them are different like one zero only then will it be assigned error. So for that we are taking C3s or C4 which is stored in V. So V tells the signed error, not C4.

---

### Question 7 (`SD-01` Tradeoffs & Contract — Short Answer)

Why does `add_binary` pre-allocate `std::string num(n, '0')` and write `num[i] = '1'` instead of prepending `num = bit + num` on each iteration, and what happens inside `add_binary` if a caller passes `"0b"` directly without going through `get_binary()`? (1–2 lines)

**Answer:** In add binary function, we pre-allocate memory instead of string concatenation because pre-allocating memory is more efficient and it is also easier for the developer, that is me, to work with String concatenation requires the mindfulness of the order in which they are added, otherwise the string can be messed up. You need to see that the string you are adding is also correct. But when we pre-allocate and then using indexing we just assign 1, we don't need to see any extra information. We already have the index as we are working upon and we have num. So we just simply assign 1 in place of 0.
If the caller passes 0b into the function without going through getBinary, then since in the function we are checking whether the individual characters at positions is equal to 0 or not. If equal to 0 then false otherwise it's true. So since b is not equal to 0, it will automatically get true. Whatever number is located first, a or b, it will be assigned true and it will work. So the output will be wrong as we have not provided the proper input. But the function will work.

Speech to test used.

---

## Grading (`7 / 7` Correct — `SD-01` & `Build 1` `[x]` Cleared)

- **Question 1 (`SD-01`):** Correct (`false` — `'0'`-padding preserves unsigned value `"0011"` = `+3`, not signed two's complement `-1`).
- **Question 2 (`SD-01`):** Correct (`false` — when `n == 0`, `std::size_t i{n - 1}` wraps to `SIZE_MAX` before the loop starts).
- **Question 3 (`Build 1`):** Correct (`false` — `std::string` buffers inside `std::array<std::string, 3>` allocate $O(n)$ space).
- **Question 4 (`Build 1`):** Correct (`true` — `std::ws` skips bare `Enter` interactively, whereas `std::getline` + `strip()` handles blank `Cin` immediately).
- **Question 5 (`Build 1`):** Correct (`false` — missing `b_count == 1` and non-empty `substr(2)` lets `"0bb1"` and `"0b"` leak through).
- **Question 6 (`Build 1` + `SIM1.cv`):** Correct (`Sum = 0010`, `C4 = 1`, `V = 0`; explains `C4` is the MSB carry-out on raw bit addition while `V = C3 ^ C4` detects signed overflow).
- **Question 7 (`SD-01` + `Build 1`):** Correct (pre-allocation avoids concatenation copies/ordering overhead; raw `"0b"` into `add_binary` treats `'b' != '0'` as `true`/`1` and outputs a wrong sum).