# Valgrind and AI Memory Tracer

## 1. Heap Example

### Valgrind Command

```bash
valgrind ./heap_example
```

### Valgrind Output

```text
==3208== Memcheck, a memory error detector
==3208== Copyright (C) 2002-2024, and GNU GPL'd, by Julian Seward et al.
==3208== Using Valgrind-3.26.0 and LibVEX; rerun with -h for copyright info
==3208== Command: ./heap_example
==3208== 
heap_example: allocations and a deliberate leak
  alice=0x4a91480 name=0x4a914d0 age=30
  bob=0x4a91520 name=0x4a91570 age=41
==3208== 
==3208== HEAP SUMMARY:
==3208==     in use at exit: 6 bytes in 1 blocks
==3208==   total heap usage: 5 allocs, 4 frees, 1,066 bytes allocated
==3208== 
==3208== LEAK SUMMARY:
==3208==    definitely lost: 6 bytes in 1 blocks
==3208==    indirectly lost: 0 bytes in 0 blocks
==3208==      possibly lost: 0 bytes in 0 blocks
==3208==    still reachable: 0 bytes in 0 blocks
==3208==         suppressed: 0 bytes in 0 blocks
==3208== Rerun with --leak-check=full to see details of leaked memory
==3208== 
==3208== For lists of detected and suppressed errors, rerun with: -s
==3208== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
```

#### My observations
Valgrind reported five allocations, four frees and
six bytes of definitely lost memory.
I expect the leaked memory belongs to Alice's name.
Alice's structure was freed without freeing her name.

#### My conclusion
Freeing a structure does not automatically free memory
allocated separately and pointed to by that structure.

---

## 2. Aliasing Example

### Valgrind Command

```bash
valgrind ./aliasing_example
```

### Valgrind Output

```text
==5349== Memcheck, a memory error detector
==5349== Copyright (C) 2002-2024, and GNU GPL'd, by Julian Seward et al.
==5349== Using Valgrind-3.26.0 and LibVEX; rerun with -h for copyright info
==5349== Command: ./aliasing_example
==5349== 
aliasing_example: aliasing and use-after-free (Valgrind should report it)
  a=0x4a91480 b=0x4a91480 a[2]=22 b[2]=22
  after free(a): b=0x4a91480 (dangling)
==5349== Invalid read of size 4
==5349==    at 0x40012F2: main (aliasing_example.c:42)
==5349==  Address 0x4a91488 is 8 bytes inside a block of size 20 free'd
==5349==    at 0x48538BF: free (vg_replace_malloc.c:990)
==5349==    by 0x40012CE: main (aliasing_example.c:38)
==5349==  Block was alloc'd at
==5349==    at 0x4850858: malloc (vg_replace_malloc.c:447)
==5349==    by 0x40011E4: make_numbers (aliasing_example.c:12)
==5349==    by 0x4001272: main (aliasing_example.c:30)
==5349== 
  reading b[2]=22
==5349== Invalid write of size 4
==5349==    at 0x4001312: main (aliasing_example.c:44)
==5349==  Address 0x4a9148c is 12 bytes inside a block of size 20 free'd
==5349==    at 0x48538BF: free (vg_replace_malloc.c:990)
==5349==    by 0x40012CE: main (aliasing_example.c:38)
==5349==  Block was alloc'd at
==5349==    at 0x4850858: malloc (vg_replace_malloc.c:447)
==5349==    by 0x40011E4: make_numbers (aliasing_example.c:12)
==5349==    by 0x4001272: main (aliasing_example.c:30)
==5349== 
==5349== Invalid read of size 4
==5349==    at 0x4001320: main (aliasing_example.c:45)
==5349==  Address 0x4a9148c is 12 bytes inside a block of size 20 free'd
==5349==    at 0x48538BF: free (vg_replace_malloc.c:990)
==5349==    by 0x40012CE: main (aliasing_example.c:38)
==5349==  Block was alloc'd at
==5349==    at 0x4850858: malloc (vg_replace_malloc.c:447)
==5349==    by 0x40011E4: make_numbers (aliasing_example.c:12)
==5349==    by 0x4001272: main (aliasing_example.c:30)
==5349== 
  wrote b[3]=1234
==5349== 
==5349== HEAP SUMMARY:
==5349==     in use at exit: 0 bytes in 0 blocks
==5349==   total heap usage: 2 allocs, 2 frees, 1,044 bytes allocated
==5349== 
==5349== All heap blocks were freed -- no leaks are possible
==5349== 
==5349== For lists of detected and suppressed errors, rerun with: -s
==5349== ERROR SUMMARY: 3 errors from 3 contexts (suppressed: 0 from 0)
```

#### My observations
Valgrind reported three errors but no memory leaks.
The errors occurred due to use-after-free.
Lines 42, 44 and 45 access memory freed on line 38.

#### My conclusion
Freeing memory affects all pointers that reference it.
A successful read or write does not mean the access
was valid.