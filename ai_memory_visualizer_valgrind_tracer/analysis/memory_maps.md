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

After going through the source code, I noticed that the
AI hadn't identified which stack frames the variables
belonged to or fully explained their lifetimes.

The marker variable is declared within walk_stack() and
is valid until that particular recursive call returns.

The other variables, local_int, local_buf and p_local,
are declared within dump_frame(). When this function
returns, those variables no longer exist. Each time
dump_frame() is called, new instances are created.

### My conclusion

I found that even though the memory addresses were the 
same when entering and exiting each depth, they weren't
the same instances of the variables. The program was
reusing the same memory locations.

Overall, the AI correctly understood the recursion, 
the 48-byte difference between marker addresses
and what p_local was pointing to. But, a second glance at
the source code was needed to understand the stack frame
structure and variable lifetimes.

This shows why it's important to understand and check
the information provided by AI rather than just assuming
it's correct.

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

The AI correctly identified the pointer aliasing and
use-after-free issues. But, it didn't identify the
size of the allocated memory or fully explain the
lifetime of the local pointer arr.

I found that memory was allocated for five integers 
within make_numbers(). The address was returned to a
and then copied to b, meaning both pointers reference
the same allocation.

When free(a) is called, the lifetime of the allocated
memory ends and both pointers become dangling pointers.

### My conclusion

It appears that freeing memory through one pointer also
affects any other pointers referencing that memory.

Even though the program was able to read and write to
the released memory without crashing, this doesn't
mean the memory access was valid.

The AI correctly identified the memory misuse,
but checking the source code helped me understand
the allocation size and why the issue occurred.