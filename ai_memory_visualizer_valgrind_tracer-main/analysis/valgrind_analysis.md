Valgrind & AI Memory Tracer

1. Introduction

This project analyzes memory management problems in C programs, focusing on heap allocation, pointer aliasing, memory leaks, use-after-free, and invalid memory access.

The objective is to understand how memory errors occur and how Valgrind can identify them.

Three programs were examined:

* heap_example.c
* aliasing_example.c
* crash_example.c

The analysis is based on the source code, program behavior, and memory ownership relationships.

2. Testing Environment

Development environment:

* Operating System: macOS
* Architecture: Apple Silicon
* Compiler: GCC
* Compilation flags: -Wall -Wextra -Werror -pedantic -std=gnu89 -g

All four programs compiled successfully using the provided Makefile.

Valgrind was not available in the native macOS environment. Therefore, actual Valgrind execution and diagnostic output could not be captured.

The Valgrind findings below are source-code-based predictions, not verified Valgrind results.

3. Heap Example Analysis

3.1 Program Description

The heap_example.c program defines a Person structure containing:

* A character pointer named name.
* An integer named age.

The person_new() function dynamically allocates memory for the Person structure and its name string using malloc().

Two Person objects are created:

* Alice, age 30.
* Bob, age 41.

3.2 Memory Allocations

Each Person requires two separate heap allocations.

Allocation	Requested size	Purpose
Alice structure	sizeof(Person)	Stores Alice’s information
Alice name	6 bytes	Stores “Alice\0”
Bob structure	sizeof(Person)	Stores Bob’s information
Bob name	4 bytes	Stores “Bob\0”

On the 64-bit environment used for the observed execution, sizeof(Person) is expected to be 16 bytes.

There are four successful heap allocations in total.

3.3 Memory Ownership

After person_new() returns, the caller owns the returned Person pointer and is responsible for releasing both allocations.

Bob is cleaned up correctly:

free(bob->name);
free(bob);

However, Alice is cleaned up using:

person_free_partial(alice);

The function is:

static void person_free_partial(Person *p)
{
    if (!p)
        return;
    free(p);
}

This function releases the Person structure but does not release the dynamically allocated name.

3.4 Identified Memory Issue

Error type: Memory leak (definitely lost allocation expected).

The Alice structure is freed, but the memory allocated for "Alice" remains allocated.

When the Person structure is freed, its name pointer is lost.

Consequently, the program no longer has access to the address needed to release the name allocation.

This is a leak caused by lost ownership.

Expected leaked allocation:

* Allocation location: person_new().
* Allocation statement: malloc(len + 1).
* Requested size: 6 bytes.
* Affected object: Alice’s name string.

The Bob allocations are both released correctly.

3.5 Expected Valgrind Findings

If executed using Memcheck with full leak checking, the expected findings are:

* One definitely lost allocation.
* Approximately 6 bytes definitely lost.
* No expected invalid reads.
* No expected invalid writes.
* No expected use-after-free.

The error-handling path also contains the same cleanup problem. If one Person allocation succeeds and the other fails, person_free_partial() can leak the successfully created Person’s name.

4. Aliasing Example Analysis

4.1 Program Description

The aliasing_example.c program dynamically allocates an integer array using malloc().

The function make_numbers() initializes five integers:

arr[i] = i * 11;

The resulting array contains:

0, 11, 22, 33, 44

In main(), the following assignment occurs:

b = a;

Both pointers now contain the same heap address.

4.2 Pointer Aliasing

Before memory is released:

STACK
a ──────────────┐
                |
b ──────────────┤
                |
                v
HEAP
+-----------------------+
| arr[0] = 0            |
| arr[1] = 11           |
| arr[2] = 22           |
| arr[3] = 33           |
| arr[4] = 44           |
+-----------------------+

The pointers a and b are aliases.

They reference the same allocated array, not separate arrays.

4.3 Memory Deallocation

The following statement executes:

free(a);

This releases the heap allocation.

However, b still contains the old address.

The pointer b becomes a dangling pointer because the memory it references has been freed.

The pointer variable itself still exists, but the allocated array’s lifetime has ended.

4.4 Identified Memory Issues

Error 1: Invalid read (use-after-free).

The following statement accesses the released allocation:

printf("  reading b[2]=%d\n", b[2]);

The program attempts to read the third integer from memory that has already been freed.

Expected Valgrind classification:

* Invalid read of size 4.
* Use-after-free.
* Affected object: dynamically allocated integer array.

Error 2: Invalid write (use-after-free).

The next statement is:

b[3] = 1234;

This attempts to modify the fourth integer in the same released allocation.

Expected Valgrind classification:

* Invalid write of size 4.
* Use-after-free.
* Affected object: dynamically allocated integer array.

The subsequent statement:

printf("  wrote b[3]=%d\n", b[3]);

also attempts to read the released memory.

This can produce another invalid-read diagnostic.

4.5 Memory Ownership Explanation

Although both pointers reference the same allocation, freeing memory through a does not automatically change the value stored in b.

The allocation has one lifetime, regardless of how many pointers reference it.

The program must ensure that no pointer is used after the allocation has been released.

The correct ownership strategy is to free the allocation once and ensure all aliases are no longer used.

5. Crash Example Analysis

5.1 Program Description

The crash_example.c program defines a function named allocate_numbers().

The function checks whether the requested number of elements is positive:

if (n <= 0)
    return NULL;

In main(), the variable is initialized as:

int n = 0;

Therefore, the function immediately returns NULL.

No heap allocation occurs.

5.2 Identified Memory Issue

The returned value is assigned to:

nums = allocate_numbers(n);

Consequently:

nums == NULL

However, the next statement is:

nums[0] = 42;

This attempts to write an integer through a NULL pointer.

A NULL pointer does not reference a valid integer object.

Therefore, the operation results in undefined behavior and is expected to cause a segmentation fault on the tested platform.

5.3 Expected Valgrind Findings

The expected Memcheck diagnostic is:

* Invalid write of size 4.
* Address 0x0 is not a valid writable memory location.
* The invalid access occurs at nums[0] = 42.

The failure is caused by dereferencing NULL, not by accessing previously freed memory.

There is no successful heap allocation in this execution path.

5.4 Root Cause

The program fails to check whether allocate_numbers() returned NULL before accessing the array.

A safer implementation would check the pointer:

nums = allocate_numbers(n);
if (!nums)
{
    printf("Memory allocation failed or invalid size\n");
    return 1;
}

This prevents the invalid write.

6. AI Analysis Review

AI explanations were treated as hypotheses and checked against the actual source code.

6.1 Incorrect Explanation: Pointer Aliasing

An initial AI-style explanation might claim:

“Because a and b are separate pointer variables, freeing a does not affect the memory referenced by b.”

This explanation is incorrect.

Although a and b are separate variables, both contain the same address because of:

b = a;

Calling free(a) releases the shared allocation.

The value stored in b does not automatically become NULL.

Therefore, accessing b[2] or modifying b[3] afterward results in use-after-free.

6.2 Corrected Explanation

Pointer variables can be different while referencing the same memory allocation.

Freeing an allocation through one pointer ends the lifetime of that allocated object.

All other pointers referencing that allocation become dangling pointers.

The program must not access the allocation through any of those pointers after it has been freed.

6.3 Additional Observation: Heap Cleanup

The heap example also demonstrates why freeing only the outer structure is insufficient when that structure owns another dynamically allocated object.

The Person structure contains a pointer to a separately allocated string.

Both allocations require independent cleanup.

Failing to release the name before freeing the structure causes a memory leak.

7. Summary of Expected Memory Errors

Program	Memory issue	Affected object
heap_example.c	Memory leak	Alice’s name
aliasing_example.c	Invalid read	Released integer array
aliasing_example.c	Invalid write	Released integer array
aliasing_example.c	Additional invalid read	Released integer array
crash_example.c	Invalid write	NULL pointer dereference

These are source-code-based expectations. Exact Valgrind diagnostic counts, stack traces, and byte summaries have not been verified.

8. Conclusion

This project demonstrates how incorrect memory management creates serious problems in C.

The heap example demonstrates that dynamically allocated memory must be released correctly and that losing ownership of an allocation causes memory leaks.

The aliasing example demonstrates that multiple pointers can reference the same allocation. Releasing memory through one pointer invalidates access through every other alias.

The crash example demonstrates that checking pointer validity is essential before accessing dynamically allocated memory.

The most important lesson is that memory allocation, ownership, and lifetime must be understood together.

Valgrind can help identify these problems, but understanding the underlying code is necessary to explain why each diagnostic occurs.
