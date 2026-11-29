# 03. Expressions, Functions, and Control Flow

[Previous](02-numbers.md) · [Course](../README.md) · [Next](04-objects-addresses.md)

**Goal:** Understand argument passing, side effects, and evaluation order. Do not assume C evaluates expressions in the same order as Python.

## Functions and Values

The declaration `int doubled(int value)` defines the function's type: an argument of type `int` and a return value of type `int`. In C, arguments are passed **by value**. When a function is called, it receives a copy of the value, even if that value is a pointer. Modifying a local parameter does not affect the variable in the calling function. Structures can also be passed and returned by value.

`void` in the return type means that the function does not return a value; `void` as the only element in the parameter list means that the function takes no parameters. In C17, the declaration `int f()` does not specify the number or types of parameters, so we write `int f(void)`. In C23, the meaning of an empty parameter list has been changed: it means that the function takes no parameters.

In Python, `return` without a value returns `None`; in C, a function with a `void` return type cannot be used as a regular value. Returning a pointer requires separate consideration of the lifetime of the object it points to.

## Precedence is not evaluation order

**Operator precedence** determines the grouping: multiplication binds more tightly than addition. **Associativity** determines grouping when operators have the same precedence. Neither determines a general order of operand evaluation. In Python, arguments are evaluated from left to right; in C, you cannot rely on the order of evaluation of arguments in `f(g(), h())`.

A **side effect** is, for example, modifying an object or performing I/O. The **"sequenced before"** relationship means that the order of calculations is guaranteed. For `&&` and `||`, the left operand is evaluated first; the right operand is only evaluated if necessary. This is called the short-circuit evaluation of logical expressions. For `?:`, the condition is evaluated first, and then only one of the branches is executed. One full expression is also evaluated before the next.

```mermaid
flowchart TD
    A["Left operand of &&"] --> B{"True?"}
    B -->|"yes"| C["Evaluate the right operand"]
    B -->|"no"| D["Result: false"]
```

`i++` yields the original value and increments `i`; `++i` provides the incremented value. In the expression `f(i++, i++)`, the changes to the scalar object are not ordered relative to each other. This leads to undefined behavior in C. The parentheses around the arguments do not help. Put the changes in separate full expressions.

In the case of `f(g(), h())`, where `g` and `h` simply print different labels and return, both label orders are possible, and this is not an error in itself. However, in `f(i++, i++)`, it is not possible to simply list two valid orders: conflicting changes to the same object are not ordered, so the language does not guarantee any result. If you need to call a function with two consecutive values, use `int first = i++;`, then `int second = i++;`, and only then `f(first, second)` (provided that both increments are valid). Now, the order is determined by the full expressions, not the order of the arguments.

## Syntax that pays off quickly

In C, zero means false, and a non-zero scalar value means true. In C17, `bool` is provided by `<stdbool.h>`. `=` performs assignment, and `==` performs comparison. Assignment is an expression, so a statement like `if (x = 1)` is syntactically valid and usually triggers a warning.

`for (init; condition; step)` initializes once, then checks the condition before each iteration. `continue` in a `for` loop goes to the step expression and then to the condition. A `switch` statement without `break` continues to the next case: this **fallthrough** behavior must be intentional. `goto` can be useful for a single resource release path; an example will be in lesson 11.

## Practice

[03_expressions.c](../src/03_expressions.c) demonstrates passing by value, short-circuit evaluation, and simple loops.

```sh
make build/03_expressions
./build/03_expressions
```

Expect `x=7, returned=14`, with only `checked=0`, then `total=8` and `before=7, after=9, x=9`.

1. Replace `&&` with `||` and predict the `nonzero` calls.
2. Rewrite the loop using `while`, preserving the behavior of `continue`.
3. Explain why it's not possible to check the boundaries after accessing an array element and why `index < count && values[index] > 0` correctly defines the order when `values`, `count`, and the index are valid.

<details>
<summary>Self-check</summary>

With `||`, the second call is necessary because the first returns false. In the `while` loop, the counter must be advanced manually before `continue` to avoid an infinite loop. Short-circuit evaluation prevents out-of-bounds access only when the index and length are correctly checked, including the lower bound and rules for converting signed and unsigned types.

</details>

**Further reading:** chapters 4–5, *Order of Evaluation*, *Selection Statements*, *Iteration Statements*.
