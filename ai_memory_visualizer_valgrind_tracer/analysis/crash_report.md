## Crash Report

### Description of the crash

The program terminates with a segmentation fault after
requesting an allocation with n = 0.

### Root cause analysis

The allocate_numbers() function returns NULL when n is 0.
This occurs before malloc() is called.

The returned value is assigned to nums. The program then
attempts to assign 42 to nums[0] without checking whether
the pointer is NULL.

### Memory behaviour

```text
n = 0
   |
allocate_numbers(0)
   |
Returns NULL
   |
nums = NULL
   |
nums[0] = 42
   |
Invalid memory write
   |
Segmentation fault
```

The pointer nums is a local stack variable intended to
reference heap memory. However, no heap allocation is
created for the array.

### Why the memory access is invalid

The pointer nums does not reference a valid memory object.

Attempting to write through a NULL pointer is undefined
behaviour, which results in a segmentation fault during
this execution.

### Suggested fix (Optional)

Check whether nums is NULL before attempting to access
memory through it.

```c
nums = allocate_numbers(n);

if (nums == NULL)
    return (1);

nums[0] = 42;
```

This would prevent the invalid memory access.

No changes have been made to the original source code ast this time.