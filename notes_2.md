Chapter 2
=========


#define creates a macro (textual substitution).

enum creates a type that groups related integer constants.

Variables of that enum type can represent those named values.

How Variables map to memory??
Allocating memory , Labeling them using the variable name , encoding the value in the memory

In RAM, everything is just raw 0s and 1s. The data type tells the CPU how many bytes to read and how to decode those bits.

This is an example of an external name: a name used to identify something that can be accessed across different source files.

A symbol is simply a name that the compiler records for something in your program.

These names are recorded in the object file (.o).
Think of a symbol as an entry in a list of names that the linker can use.

Defined symbol: This file provides the actual implementation or definition.

Undefined symbol: This file refers to something that it expects another file or library to provide.

Symbol resolution: The linker finds the matching definition for an undefined reference.

External linkage means two files can use them, internal means only that particular function can use them.

static: Can make a file-level variable or function private to its source file.


# Chapter 2 – Types, Operators and Expressions

**Reference:** The C Programming Language – Kernighan and Ritchie, 2nd Edition

**Learning approach:** C → Compiler → RISC-V RV32I Assembly → Hardware → Practice

**Target:** Embedded C development using NEORV32.

## Chapter Overview

C programs manipulate data using variables, constants, operators and expressions.

- Variables store data.
- Data types determine how data is interpreted and represented.
- Constants represent fixed values.
- Operators perform operations.
- Expressions combine values and operators.

The compiler translates C code into machine instructions that execute on the processor.

---

## 2.1 Variable Names

### What is a variable name?

A variable name is an identifier used to refer to a data object in a C program.

Example:

```c
int temperature;
int sensor_value;
int count;
```

### Rules

1. Names can contain letters, digits and underscores.
2. A name cannot begin with a digit.
3. Uppercase and lowercase letters are different.
4. C keywords cannot be used as variable names.
5. Avoid starting names with underscores because they may be reserved for system/library use.
6. Use meaningful names to improve readability.

### Valid names

```c
int count;
int sensor_value;
int ADC_value;
int temperature1;
```

### Invalid names

```c
int 1count;
int sensor-value;
int float;
```

### RISC-V connection

The variable name is meaningful at the C programming level. The processor does not understand the name itself.

Example:

```c
int count = 10;
count = count + 1;
```

Illustrative RV32I assembly:

```asm
li   t0, 10
addi t0, t0, 1
```

- `count` is the C identifier.
- `t0` is a RISC-V temporary register.
- `li` loads a value (assembler pseudo-instruction).
- `addi` adds an immediate value.

The compiler decides whether a variable is stored in a register or memory.

**Memory point:** Variable names are software identifiers, not physical registers.

---

## 2.2 Data Types and Sizes

### 1. Basic data types

| Data type | Purpose |
|---|---|
| `char` | Character-sized integer |
| `int` | Integer values |
| `float` | Single-precision floating-point values |
| `double` | Double-precision floating-point values |

Additional integer modifiers:

- `short`
- `long`
- `signed`
- `unsigned`

### 2. Why do data types matter?

A data type determines the range of values an object can represent and the operations that can be performed on it.

It also tells the compiler how to access and interpret the object's representation.

### 3. Typical sizes in RV32 NEORV32 (ILP32 environment)

| Type | Size |
|---|---:|
| `char` | 1 byte |
| `short` | 2 bytes |
| `int` | 4 bytes |
| `long` | 4 bytes |
| `long long` | 8 bytes |
| `float` | 4 bytes |
| `double` | 8 bytes |

These are typical ABI sizes, not universal sizes required by C.

### 4. Signed and unsigned

An 8-bit value has 256 possible bit patterns.

**Unsigned:**

- Range: 0 to 255.
- All bits contribute to a non-negative value.

**Signed (two's complement):**

- Range: -128 to +127.
- The most significant bit contributes a negative weight.

Example:

```text
Bit pattern: 11111111

Unsigned interpretation = 255
Signed interpretation   = -1
```

The bits are identical. Their interpretation is different.

### 5. Why use signed and unsigned?

| Application | Suitable type |
|---|---|
| Temperature with negative values | `int` or `int8_t` |
| Battery percentage | `uint8_t` |
| Raw ADC reading | `uint16_t` |
| Motor speed with direction | `int16_t` |

Use unsigned when values are non-negative and the full positive range is useful.

Use signed when values can be negative as well as positive.

### 6. RISC-V connection

RISC-V RV32I has 32-bit general-purpose registers.

When loading smaller data types, the processor extends the value to 32 bits.

| Instruction | Operation |
|---|---|
| `lb` | Load signed byte |
| `lbu` | Load unsigned byte |
| `lh` | Load signed halfword |
| `lhu` | Load unsigned halfword |
| `lw` | Load 32-bit word |
| `sb` | Store byte |
| `sh` | Store halfword |
| `sw` | Store word |

Example:

```asm
lb  t0, 0(s0)
lbu t1, 0(s0)
```

If memory contains `11111111`:

- `lb` sign-extends to `0xFFFFFFFF` (-1).
- `lbu` zero-extends to `0x000000FF` (255).

**Hardware point:** Sign extension preserves signed numerical interpretation. Zero extension preserves unsigned numerical interpretation.

### 7. Checking sizes using sizeof

```c
#include <stdio.h>

int main(void)
{
    printf("char: %zu bytes\n", sizeof(char));
    printf("short: %zu bytes\n", sizeof(short));
    printf("int: %zu bytes\n", sizeof(int));
    printf("long: %zu bytes\n", sizeof(long));
    printf("float: %zu bytes\n", sizeof(float));
    printf("double: %zu bytes\n", sizeof(double));

    return 0;
}
```

`sizeof` returns the size of an object or type in bytes.

### 8. Fixed-width integer types

The `<stdint.h>` header provides types with specified widths when supported.

```c
#include <stdint.h>

int8_t temperature;
uint8_t battery;
uint16_t adc_value;
int32_t motor_speed;
```

These are useful in embedded systems because the intended bit width is explicit.

---

## Practice and Exercises

### K&R Exercise 2-1 – Pending

Write a program to determine the ranges of:

- `char`
- `short`
- `int`
- `long`

For both signed and unsigned forms.

The exercise asks you to:
1. Print appropriate values from standard headers.
2. Determine ranges through direct computation.
3. Optionally investigate floating-point ranges.

Useful headers:
- `<limits.h>`
- `<float.h>`

Do not just hardcode the answers. Make the program determine them.

### Additional embedded practice

1. Write a program that stores a battery percentage in an unsigned type.
2. Store a temperature that can be negative.
3. Display the sizes of different data types.
4. Explain why `lb` and `lbu` produce different results for the same memory byte.
5. Predict the result of interpreting `11111111` as signed and unsigned.

---

## Progress Tracker

- [x] 2.1 Variable Names
- [ ] 2.2 Data Types and Sizes
  - [x] Basic types
  - [x] Integer modifiers
  - [x] Signed and unsigned
  - [x] Two's complement introduction
  - [x] RISC-V signed/unsigned load introduction
  - [ ] Floating-point sizes
  - [ ] `<limits.h>` and `<float.h>`
  - [ ] K&R Exercise 2-1

**Current position:** Chapter 2 → Section 2.2 → Floating-point types and ranges.

**Learning rule:** A section is marked complete only after understanding, coding, solving exercises and explaining the concept without notes.
