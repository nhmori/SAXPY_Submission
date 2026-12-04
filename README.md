# SAXPY C and x86-64 Assembly Project

**Group Members:** Spencer Caleb Lim Un

## Performance Analysis
The Assembly (x86-64) implementation using scalar SIMD instructions (`movss`, `mulss`, `addss`) was significantly faster than the standard C implementation. Below are the average execution times over 30 runs for each test size:

| Vector Size (n) | C Execution Time (Avg) | Assembly Execution Time (Avg) | Speedup |
| :--- | :--- | :--- | :--- |
| 2^20 (1,048,576) | 2.8333 ms | 1.0333 ms | ~2.74x faster |
| 2^24 (16,777,216) | 43.0333 ms | 14.9667 ms | ~2.87x faster |
| 2^30 (1,073,741,824) | 2820.0333 ms | 1263.3000 ms | ~2.23x faster |

**Analysis:** 
The manual assembly code strictly utilizes the `xmm` registers to process the floats directly in hardware. The C compiler, even with optimizations, generates slightly more overhead in the loop logic (branching and memory management), resulting in the ASM version consistently finishing in roughly half the time. 

## Correctness Checks
The C version serves as the sanity check "answer key." The x86-64 assembly version output matches the C version perfectly for the first 10 elements of all test sizes. 

*(Screenshot attached below)*
![Console Output](screenshot.png) 

## Video Demonstration
[Insert your YouTube Video Link Here]