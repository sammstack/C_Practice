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



