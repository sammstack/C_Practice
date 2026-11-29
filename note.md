1.1 hello world!
================
• int main(): Leaves the parameter check open in older C (accepts anything without error), while in C++ and modern C (C23+) it means zero arguments.
• int main(void): Strictly locks the function to accept zero arguments in all versions of C and C++, forcing the compiler to throw an error if anything is passed.

The string "hello, world\n" sits in read-only memory in the program file. (printf) receives its address.

$? is the shell variable of 0 in return 0.

Why return exit codes: Programs return 0 or 1 not for humans to echo manually, but so other programs and scripts can automatically check $? to decide whether to continue or stop on an error.

1.2 Variables and arithmetic
============================

Each local variable is a slot on the stack. It is not cleared, so it holds garbage until you assign it.

Integer division truncates. 5 / 9 is 0, not 0.555. Write 5.0 / 9.0, or multiply first: 5 * (fahr - 32) / 9

If an expression mixes int and float, the int is converted to float first.

1.3 for statement
=================
Use for when you count, and while when you wait for a condition.

1.4 Symbolic constants
======================
#define is text substitution done before compilation. There is no variable, no memory and no type.
#define just does a blind text find-and-replace before compilation, it doesn't create a real variable in RAM

1.5 File copying 
================
Symbolic constants : can't be replaced as its fixed but holds no memory 
#define LOWER

State Variables : holds data and changes to the data when called and still hold no memory 
#define LOWER 20

1.6 Arrays
==========
When you write c - '0', C replaces both characters with their secret ASCII numbers and subtracts them:
• Suppose c is '7' (which is 55).
• '0' is 48.
• c - '0' becomes 55 - 48, which equals 7! as simply adding the values by array index list in adding its ascii values, using c-0 adds the catual value.
char str[] = "123";
int sum = (str[0] - '0') + (str[1] - '0') + (str[2] - '0');

1.7 Functions
=============
• Multi-file C programs: Put helper functions in helper.c, declare their prototypes at the top of main.c, and compile all .c files together (gcc main.c helper.c -o output) so the linker connects them.d
