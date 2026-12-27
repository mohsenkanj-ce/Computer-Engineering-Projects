# Matrix Multiplication Optimization with Vector Instructions (C++)

How much faster does the same matrix multiplication run when the compiler is allowed to optimize and use AVX2 SIMD instructions? This project measures it on square integer matrices from 16 × 16 to 512 × 512 and checks the generated assembly for vector instructions.

## Method

- A baseline triple-loop multiplication (`src/matrix_multiply.cpp`) timed with `std::chrono::high_resolution_clock`.
- The same code rebuilt in Visual Studio with different compiler settings:
  - **Baseline:** Debug, no optimization (`/Od`)
  - **Optimized:** Release, `/O2` + `/arch:AVX2`
  - **Full optimization:** Release, `/Ox` + `/arch:AVX2`
  - **Auto-parallelization:** `/Qpar`
- The compiler-generated assembly was inspected to confirm that SIMD (XMM/AVX) registers were used.

## Results

| Matrix size | Baseline (`/Od`) | `/O2` + AVX2 | `/Ox` + AVX2 |
|---|---|---|---|
| 64 × 64 | 4 ms | 0.36 ms | 0.37 ms |
| 128 × 128 | 35 ms | 3.36 ms | 3.22 ms |
| 256 × 256 | 286 ms | 26.8 ms | 25.2 ms |
| 512 × 512 | — | 206 ms | 199 ms |

At 256 × 256, optimization with AVX2 runs about **11× faster** than the baseline.

![Performance comparison](screenshots/performance_comparison.png)

**Vector (XMM) registers in the optimized assembly**

![XMM registers](screenshots/xmm_registers.png)

## How to run

1. Create a C++ console project in Visual Studio and add the files in `src/`.
2. Build in Debug for the baseline, then in Release with `/O2` or `/Ox` and **C/C++ → Code Generation → Enable Enhanced Instruction Set → AVX2**.
3. Run with Ctrl + F5. Times for each matrix size print to the console.

## Tools

C++ · Visual Studio (MSVC) · AVX2 / SIMD · x86 assembly analysis
