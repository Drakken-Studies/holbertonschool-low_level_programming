# AI Memory Visualizer and Valgrind Tracer

## Task 0 - Memory Maps

### Method

The AI received the terminal output from each program. The memory maps and findings are based on these outputs.

The AI analysis requires manual verification against the source code.

---

## 1. Stack Example

### AI Analysis

The program demonstrates recursion and stack memory.

#### Memory Map

```text
Higher memory addresses
        |
Depth 0 | marker = 0
        | 0x7fff073f1934
        |
Depth 1 | marker = 10
        | 0x7fff073f1904
        |
Depth 2 | marker = 20
        | 0x7fff073f18d4
        |
Depth 3 | marker = 30
        | 0x7fff073f18a4
        |
Lower memory addresses
```

**Stack frames and local variables:**

Each recursion level displays different variable addresses. The marker addresses decrease by 48 bytes at each level.

**Heap allocations:**

No heap allocations are visible.

**Pointer values and aliases:**

At each depth, p_local points to local_int.

```text
p_local --> local_int
```

**Object lifetimes:**

Each marker appears to remain valid until its recursion level returns.

```text
Enter: 0 -> 1 -> 2 -> 3
Exit:  3 -> 2 -> 1 -> 0
```

**AI limitations:**

The output does not confirm the exact stack frame layout or whether the program reuses memory for local variables.

### Manual Review

Incorrect or incomplete AI findings

After going through the source code, I noticed that the AI had grouped marker, local_int, local_buf and p_local into the same stack frame. These variables are actually declared in two separate functions.

The AI also didn't fully explain when these variables are created and when they stop existing.

Corrections

The marker variable is declared within walk_stack() and remains valid until that particular recursive call returns.

The other variables are declared within dump_frame(). When this function returns, those variables no longer exist. Each time dump_frame() is called, new instances of those variables are created.

My conclusion

One of the things I found interesting was that even though the memory addresses were the same when entering and exiting each depth, they weren't necessarily the same variables. The program was reusing the same memory locations.

Overall, the AI was fairly accurate in identifying how the recursion worked and what the pointers were pointing to. However, without reviewing the source code, it couldn't accurately determine which variables belonged to each stack frame or how long they existed.

This shows why it's important to understand and check the information provided by AI rather than just assuming it's correct.

---

## 2. Heap Example

### Program Output

```text
heap_example: allocations and a deliberate leak
  alice=0x574dd8109420 name=0x574dd8109440 age=30
  bob=0x574dd8109460 name=0x574dd8109480 age=41
```

### AI Analysis

The program demonstrates heap allocations and a deliberate memory leak.

#### Memory Map

```text
STACK       HEAP

alice ----> Alice (age = 30)
            0x574dd8109420
                |
                +--> name
                     0x574dd8109440

bob ------> Bob (age = 41)
            0x574dd8109460
                |
                +--> name
                     0x574dd8109480
```

**Stack frames and local variables:**

The pointers alice and bob appear to be local variables.

**Heap allocations:**

Four separate allocations appear to exist. Each displayed address is 32 bytes apart.

**Pointer values and aliases:**

Alice and Bob point to different objects. Each object points to a separate name.

**Object lifetimes:**

The objects appear valid when the program prints their details. The output does not show when the program releases them.

**AI limitations:**

The output does not confirm the allocation sizes or which allocation causes the memory leak.

### Manual Review

Incorrect or incomplete AI findings

The AI correctly identified the four separate heap allocations but wasn't able to identify which allocation was causing the memory leak.

The AI also didn't identify the local pointer p within person_new() or explain how the allocated memory continues to exist after the function returns.

Corrections

After going through the source code, I found that both Bob's name and structure were freed correctly. However, Alice's structure was freed without freeing the memory allocated for her name.

This results in a memory leak of 6 bytes, including the null character.

The pointer p within person_new() stops existing when the function returns, but the allocated heap memory remains valid. The address is returned to either alice or bob.

My conclusion

One of the things I noticed was that freeing a structure doesn't automatically free other memory that was allocated separately and pointed to by that structure.

I also found it interesting that a local pointer can stop existing while the memory it was pointing to continues to exist.

The AI was fairly accurate in identifying the memory allocations, but without reviewing the source code, it couldn't determine which memory was freed or leaked.

This also shows that a program can appear to run correctly even though it contains memory management issues.

---

## 3. Aliasing Example

### Program Output

```text
aliasing_example: aliasing and use-after-free (Valgrind should report it)
  a=0x5bdad0908420 b=0x5bdad0908420 a[2]=22 b[2]=22
  after free(a): b=0x5bdad0908420 (dangling)
  reading b[2]=-1598604219
  wrote b[3]=1234
```

### AI Analysis

The program demonstrates pointer aliasing and use-after-free.

#### Step 1 - Before free

```text
STACK       HEAP

a ----+
      +---> 0x5bdad0908420
b ----+     Index 2 = 22
```

#### Step 2 - After free(a)

```text
STACK       HEAP

a ----+
      +--X  Released memory
b ----+
```

#### Step 3 - Invalid memory access

```text
Before free: b[2] = 22
After free:  b[2] = -1598604219

Write:       b[3] = 1234
```

**Stack frames and local variables:**

The pointers a and b appear to be local variables.

**Heap allocations:**

Both pointers appear to refer to one heap allocation.

**Pointer values and aliases:**

Both pointers become dangling pointers after free(a).

**Object lifetimes:**

The allocation lifetime ends when the program calls free(a). The pointer variables can continue to exist.

**AI limitations:**

The output does not confirm the allocation size or why the stored value changed.

### Manual Review

Incorrect or incomplete AI findings

The AI correctly identified the pointer aliasing and use-after-free issues. However, it didn't identify the size of the allocated array or the lifetime of the local pointer arr within make_numbers().

Corrections

After reviewing the source code, I found that memory was allocated for five integers. The address was returned to a and then copied to b.

When free(a) is called, both pointers lose access to valid memory because they point to the same allocation.

My conclusion

One thing I found interesting was that freeing memory through one pointer also affects any other pointers pointing to that memory.

Even though the program was able to read and write to the released memory without crashing, this doesn't mean the memory access was valid.

This shows that a program running without errors doesn't necessarily mean there aren't memory management issues.

---

## 4. Crash Example

### Program Output

```text
crash_example: deterministic NULL dereference (segmentation fault)
  requesting n=0
Segmentation fault         ./crash_example
```

### AI Analysis

The program demonstrates a possible NULL pointer dereference.

#### Step 1 - Request memory

```text
STACK       HEAP

n = 0       No confirmed allocation
```

#### Step 2 - Attempt memory access

```text
Pointer --> NULL
              X
        Invalid access
              |
       Segmentation fault
```

**Stack frames and local variables:**

The program displays n = 0.

**Heap allocations:**

No successful allocation is visible.

**Pointer values and aliases:**

The program title suggests that a pointer contains NULL.

**Object lifetimes:**

The segmentation fault terminates the program.

**AI limitations:**

The output does not confirm the pointer name or the exact instruction that causes the crash.

### Manual Review

Incorrect or incomplete AI findings

The AI correctly identified a possible NULL pointer dereference but wasn't able to identify the exact instruction that caused the crash.

It also couldn't confirm whether any heap memory had been allocated.

Corrections

After reviewing the source code, I found that allocate_numbers() returns NULL because n is 0. This happens before malloc() is called.

The program then attempts to assign 42 to nums[0], even though nums doesn't point to valid memory. This causes the segmentation fault.

My conclusion

This example shows the importance of checking whether a pointer is valid before attempting to access memory through it.

In this case, a simple NULL check before accessing nums[0] could have prevented the crash.

The AI correctly identified the likely cause, but reviewing the source code allowed me to understand exactly where and why the program failed.

---

## Overall AI Findings

The four programs demonstrate different memory behaviours:

- Stack memory and recursion.
- Heap allocations and memory leaks.
- Pointer aliasing and use-after-free.
- NULL pointer dereferencing.

Memory errors do not always cause a program to crash.

The AI memory maps are conceptual representations. Source code analysis and diagnostic tools are necessary to verify the findings.

## Overall Manual Conclusion

Overall Manual Conclusion

### What I learned

I've gained a better understanding of stack and heap memory, pointer relationships and object lifetimes. I've also learned that memory errors don't always cause a program to crash.

### What the AI identified correctly

The AI correctly identified recursion, heap allocations, pointer aliasing, use-after-free and the likely cause of the segmentation fault.

### What the AI identified incorrectly

The AI incorrectly grouped variables into the same stack frame and provided incomplete information about object lifetimes and memory allocations.

### Limitations of using AI for memory analysis

The AI can make reasonable assumptions based on terminal outputs, but these aren't always accurate or complete.

### Final conclusion

AI is a useful learning tool, but it's important to verify its findings against the source code and use diagnostic tools such as Valgrind.