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
• Multi-file C programs: Put helper functions in helper.c, declare their prototypes at the top of main.c, and compile all .c files together (gcc main.c helper.c -o output) so the linker connects them.

> [compile time] gcc code > compiler > binary > copy of./function stored in RAM and creats a call stack while running > [runtime] OS loads in into RAM > CPU takes the control.

> Whenever main() calls power(), power() is pushed onto the top of the Stack. If power() were to call another helper function multiply(), multiply() would be pushed on top of power().

> Because multiply() must finish before power() can finish, and power() must finish before main() can finish, the order of function calls naturally follows a Last-In, First-Out (Stack) pattern:
> 
   TOP (Last In, First Out)
+----------------------------+

| 3. multiply()              |  <-- Finishes & pops 1st
+----------------------------+

| 2. power()                 |  <-- Finishes & pops 2nd
+----------------------------+

| 1. main()                  |  <-- Finishes & pops last
+----------------------------+
   BOTTOM (First In, Last Out)

> Function Prototype (Declaration): int power(int base, int n);
> Function Definition: int power(int base, int n) { ... } contains the code.

 The Call Stack (RAM)

• LIFO Memory: Functions push a private Stack Frame (local variables + return address) when called, and pop it on return.
• Pass-by-Value: Arguments are copied—modifying parameters inside a function never changes the caller's original variables.
• Return Value: return p; copies the result into a CPU register before releasing the Stack Frame.
• Size Limit: Linux gives up to 8 MB per Stack (allocated in 4 KB pages as needed). Exceeding it causes a Stack Overflow (Segmentation fault).


 Stack & Address Rules

• Unclaimed, Not Wiped: Returning moves the Stack boundary up; old values remain in RAM until the next function call overwrites them.
• Initialize Variables: New Stack memory holds random garbage values—always initialize local variables (p = 1;).
• Address (&) Rules:
	• Use locally / Pass DOWN (helper(&x)): Safe (caller stays alive).
	• Return UP (return &local): Bug (callee dies, leaving a dangling pointer). Use Heap memory (malloc/free) if you must return an address.

 1.8 Arguments [Call by Value]
 ============================
> C passes copies, so a function can't change your original variable.
> Doesn't use i as a counter instead use the n as counter and count down to 0 as n is just a copy of the caller's value, Same result as version 1, with one variable fewer.

> Arguments are copies, stored in the function's own boxes.
> A parameter is a local variable you can change freely.
> Changing a parameter never affects the caller's variable.
> To change the caller's variable, pass its address (chapter 5).
> Passing an array passes the address of its first element, so the function can modify the original array.

> The caller is the function that makes the call
> A caller's varaible belongs to the caller
> In function you pass value so original data cannot be changed
> In array you give the address so the original data can be changed
> A copy of an int is 4 bytes, an address is 8 byte

using the address needs an extra step to go and fetch the value. So:
>  Small data (an int): copying is fine and simple.
>  Big data (an array): passing the address is much cheaper.
>  Need to modify the original: pass the address.

Function with arrays:

C always passes a value. When that value is a number, the function gets a copy. When that value is an address, the function can reach the original, because the copy of the address still points to the same house.

const (const int arr[]), so the compiler errors if the function tries to modify it. Use it for functions that only read the array, like one that sums or prints it.

A plain int argument is copied.
An array argument passes the address of element 0. The elements are not copied.
The function changes the caller's real array through that address.
To get an independent array, copy it element by element yourself.
  for (int i = 0; i < len; ++i)
      copy[i] = original[i];

	  
> C uses only call by value (value or address) as function gets a copy of what is passed ,Call by value and pass by value are the same thing.

> no call by reference as it gets the original variable(adr&data) itself same address,different variable name. ex: a and x



1.9 Character Arrays
=================================
Each local variable in a function comes into existence only when the function is called, and disappears when the function is exited. 
Automatic is used to refer local variables.
Automatic variables come and go with function invocation, they do not retain their values from one call to the next.
A variable created inside one room stays locked inside—other functions cannot see or touch it by passing arguments and returning a value.
If you don't save \n into the array, you just write printf("%s\n", longest); at the end when printing, which is 99% alright.
• What your forced \n sends: "Hi\n" (3 characters — password fails or size mismatches)
In C, you cannot copy arrays using an equals sign (longest = line; causes a compiler error) and so using the copy function.



• s[i] = '\0';: Places a mandatory STOP sign at the end of the string so printf doesn't read leftover memory garbage.
• i < lim - 1: Stops one slot early to leave room for the '\0' end marker.

You cannot copy arrays using to = from;. You must loop through them index by index (to[i] = from[i]).


• Step 2: from[2] is '\0'. The condition from[2] != '\0' is FALSE! The loop stops immediately without entering { } to copy '\0'.
• Because the loop stopped early, to[2] is still empty! That is why we manually write to[i] = '\0'; after the loop.



1.10
====
With extern, both files share ONE variable in the Data segment.
• Written WITHOUT extern (int score;): Linker error (multiple definition).
• Written WITH extern (extern int score;): Success! file2.c connects to file1.c's Data segment variable.
- Variables inside functions live on the temporary Stack, while uninitialized external/global variables live in the permanent .bss segment—and extern simply points to that .bss address without taking any memory of its own.

The Core Difference in One Sentence

• Local / Arguments (1.9): The function has empty sockets (to, from)—you can plug in any array you want.
• Global / extern (1.10): The variables are accessible everywhere, which forces the function to hardcode their exact names (longest, line)—making the function a one-trick pony that only works on those two arrays.


