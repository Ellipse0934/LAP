# Linear Algebra Playground

This project deals with my experiments with implementing linear algebra
routines. The goal broadly is to have accessible implementations built from
scratch which iterating on various optimization techniques and understand their
impact. Then present benchmarks for a variety of systems (CPU, GPU, iGPU).

1. GEMM (General Matrix-Matrix-Multiplication)
    - [X] Naive
    - [ ] SIMD
    - [ ] Multithreaded
    - [ ] Tiling
    - [ ] CUDA (Modernise various sergments lying around the internet)
2. Factorization
    - [ ] LU Decomposition
    - [ ] QR Factorization (with a variety of methods)
    - [ ] SVD
3. Infrastructure
    - [ ] Output docs
    - [ ] OpenBLAS
    - [ ] MKL

## Resources

1. [3Blue1Brown Linear Algebra Playlist (For introductory LA concepts)](https://www.youtube.com/watch?v=fNk_zzaMoSs&list=PLZHQObOWTQDPD3MizzM2xVFitgF8hE_ab)
2. [Matrix Computations by Golub, Van Loan (For a rigourous book from the computational perspective)](https://epubs.siam.org/doi/book/10.1137/1.9781421407944)
3. [Fundamentals of Matrix Computations by Watkins](https://onlinelibrary.wiley.com/doi/book/10.1002/0471249718)
4. [Matrix Multiplication Deep Dive (CppCon Talk on GEMM)](https://www.youtube.com/watch?v=GHctcSBd6Z4)
5. [LAPack Working Notes](https://www.netlib.org/lapack/lawns/)

