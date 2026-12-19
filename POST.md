# AI-Assisted Code Review: Evaluating an AI Reviewer Through a C printf Implementation

## 1. Introduction

As part of the AI-Assisted Code Reviewer project, I conducted an individual review of my C `printf` implementation using an AI tool.

The purpose of this task was not to generate or modify code. Instead, I wanted to evaluate how effectively AI could analyze an existing codebase, identify potential issues, explain implementation decisions, and provide useful technical feedback.

I also wanted to assess the accuracy and limitations of AI-generated feedback by comparing its observations with the actual implementation.

## 2. Focus Area: Format String Parsing and Specifier Resolution

My selected focus area was **Format String Parsing and Specifier Resolution**.

This area is central to a `printf` implementation because it determines how the format string is interpreted, how conversion specifiers are identified, and how the corresponding arguments are consumed and processed.

The review focused on the interaction between the main parsing logic and its helper functions, including how the implementation handles supported specifiers, unknown specifiers, and incomplete format sequences.

## 3. AI Prompts Used

I used an initial prompt to request a professional review of the codebase, followed by a supplementary prompt to investigate areas that needed more detailed analysis.

### Original Review Prompt

> Act as a professional C code reviewer. Your role is strictly limited to reviewing the submitted printf codebase.
>
> Do NOT rewrite, refactor, optimize, or automatically fix any code. Do NOT generate replacement code.
>
> Review the entire codebase and provide detailed feedback on the following areas:
>
> 1. Code Structure and Readability
>    - Evaluate the organization of files and functions.
>    - Assess naming conventions, modularity, and readability.
>    - Identify unnecessary complexity or unclear logic.
>
> 2. Logical Correctness
>    - Check whether the functions behave as intended.
>    - Examine the format string parsing and conversion specifier handling.
>    - Identify possible logical errors.
>
> 3. Memory Safety and Low-Level Concerns
>    - Examine pointer usage, variadic arguments, buffer sizes, and system calls.
>    - Identify possible memory safety problems or unsafe operations.
>
> 4. Edge Cases and Undefined Behavior
>    - Consider NULL inputs, empty strings, negative numbers, INT_MIN, unknown specifiers, trailing percent signs, and output failures.
>    - Identify any possible undefined behavior or unhandled cases.
>
> 5. Efficiency and Architectural Decisions
>    - Evaluate the use of write(), output buffering, function calls, and the overall design.
>    - Identify architectural trade-offs without proposing code changes.
>
> For every issue you identify:
> - Specify the affected file and function.
> - Explain the concern clearly.
> - Describe its potential impact.
> - Distinguish confirmed bugs from possible risks and design limitations.
>
> Also identify the strengths of the implementation.
>
> At the end, provide:
> - An overall assessment of the codebase.
> - A prioritized list of findings based on severity.
> - Areas that deserve further testing.
>
> Important restrictions:
> - Do not modify any files.
> - Do not provide rewritten functions.
> - Do not generate patches or replacement code.
> - Do not optimize the implementation.
> - This is a code review only, not a coding or refactoring task.

### Supplementary Review Prompt

> Thank you for the review. Please provide a supplementary review covering the areas that were not sufficiently analyzed:
>
> 1. Code Structure and Readability: evaluate naming, function length, modularity, and maintainability.
> 2. Logical Correctness: examine argument consumption, index handling, return values, and format parsing.
> 3. Memory Safety and Low-Level Concerns: examine buffer bounds, pointer handling, va_list usage, and write() return-value handling.
> 4. Efficiency and Architectural Decisions: analyze one-byte writes, buffering, and architectural trade-offs.
> 5. Undefined Behavior: distinguish C standard requirements from implementation-specific behavior, especially for trailing '%' and invalid conversion specifiers.
>
> Please also clarify whether the behavior of print_string when write() returns 0 is handled correctly.
>
> Do not rewrite, refactor, optimize, or modify any code. This is a supplementary code review only.

## 4. Summary of AI-Generated Feedback

The AI review identified several observations about the implementation.

### Code Structure and Readability

The implementation has a clear separation between parsing, output functions, and shared declarations.

The architecture is suitable for a small implementation, although adding more formatting features could increase its complexity.

### Logical Correctness

The parser handles format specifiers and advances the format index consistently.

Helper function errors are propagated to the main function.

Unknown specifiers are printed literally instead of being rejected.

### Memory Safety and Low-Level Concerns

The implementation does not use dynamic memory allocation.

The integer conversion handles `INT_MIN` without directly negating it.

The review also identified a limitation in `print_string`: it checks whether `write()` returns `-1`, but does not explicitly handle a return value of zero.

### Edge Cases and Undefined Behavior

The implementation handles NULL format strings, NULL string arguments, negative numbers, and trailing percent signs.

Unknown specifiers are handled through literal output.

### Efficiency and Architectural Decisions

The implementation uses one-byte-at-a-time `write()` calls.

Although this approach is simple, it can be inefficient because it increases the number of system calls.

## 5. Critical Evaluation of AI Feedback

AI-generated feedback was useful, but it required independent technical evaluation.

One important observation concerned the `print_string` function. The AI identified that the function checks for `write()` returning `-1`, but does not explicitly handle a return value of zero.

This matters because a zero return value means that no bytes were written. If the function continues to the next character without handling that result, the current character may be skipped while the function continues processing the string.

Another important area was format string parsing. The interaction between the main `_printf` function and its helper functions needs to be considered as a complete process. Looking at individual functions alone may not reveal problems involving index advancement, argument consumption, and error propagation.

The review also discussed unknown conversion specifiers. The implementation prints an unknown specifier literally. This behavior should not automatically be treated as a guarantee of compatibility with the standard C `printf` function.

The implementation follows its own documented behavior by printing an unknown conversion specifier literally. This is a design choice in the custom implementation, not evidence that it fully follows the standard `printf` specification.

A code reviewer should distinguish between behavior required by the project and behavior required by the C standard. The AI identified the fallback behavior, but its explanation needed a clearer distinction between these two expectations.

## 6. Reflection on AI as a Code Reviewer

This review demonstrated that AI-generated feedback can be useful for identifying implementation details, potential weaknesses, and areas that require further investigation.

However, the feedback cannot be accepted without independent verification.

By examining the source code and tracing the execution flow, I was able to confirm several observations, identify incomplete explanations, and distinguish actual implementation limitations from confirmed defects.

The most important lesson is that an effective code review requires understanding the code, its constraints, and the relevant C language behavior. AI can support this process, but the final technical judgment must remain with the developer.

## 7. Conclusion

Using AI as a code reviewer provided another perspective on my `printf` implementation and helped identify areas that deserve closer attention.

The experience showed that AI is a useful supporting tool, but it does not replace careful code reading, testing, and independent technical judgment.

A developer must verify the feedback, understand its implications, and decide whether each observation represents a confirmed bug, a potential risk, or an intentional design decision.

1. Repository URL:  
https://github.com/Roqayaalnemary/holbertonschool-printf

2. Blog Post URL:
https://www.linkedin.com/pulse/can-ai-reliable-code-reviewer-i-tested-my-own-c-printf-alnemari-wtchf/
