# What pgtbltest shows

Each process uses virtual addresses. The page table translates them to physical
addresses, one 4096-byte page at a time. The PTE holds the physical page and its
permission bits: V valid, R read, W write, X execute, U user, A accessed, D written.

| Virtual address | Flags | Meaning |
| --- | --- | --- |
| 0x0, 0x1000 | 0x5B (V R X U A) | program code, not writable |
| 0x2000 | 0x17 (V R W U) | program data |
| 0x3000 | 0x7 (V R W) | stack guard, user code can't touch it |
| 0x4000 | 0xD7 (V R W U A D) | user stack |
| 0x3FFFFFE000 | 0xC7 (V R W A D) | trapframe, kernel only |
| 0x3FFFFFF000 | 0x4B (V R X A) | trampoline, kernel only |

The other addresses shown have a PTE of 0, so they are not mapped.
0x3FFFFFD000 (USYSCALL) is one of them until the shared PID page is added.