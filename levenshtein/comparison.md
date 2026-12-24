# Levenshtein and related sequence workloads

Original corpus: 9,758 bytes, 72 words, 2,556 unordered pairs. Median wall time (ms), same inputs and exact outcomes; includes startup.

## macOS · Apple M2 Ultra

| Workload | Input | C | Opt C/C++ | Lang | Rounds |
|---|---|---:|---:|---:|---:|
| levenshtein | `levenshtein.txt` | 52.110 | 4.705 | 5.187 | 7 |
| lcs | `20 --generate 40 42` | 2.981 | 2.814 | 3.019 | 7 |
| embedding-pairs | `12 --generate 24 42` | 2.675 | 2.723 | 2.838 | 7 |
| weighted-alignment | `12 --generate 24 43` | 2.673 | 3.006 | 3.177 | 7 |
| lcs | `32512 --generate 65024 42` | 1,934.489 | 15.950 | 15.368 | 3 |
| embedding-pairs | `16384 --generate 32768 42` | 1,115.949 | 139.112 | 430.619 | 3 |
| weighted-alignment | `32768 --generate 65536 43` | 1,694.443 | 2,421.289 | 1,799.553 | 3 |

Hamming kernel (separate in-process comparison, 8,388,608 bytes × 32, nine alternating rounds; checksum 53,687,136 for all three): scalar C **21.131 ms**, NEON C **8.737 ms**, direct Kan LLVM **8.927 ms**. [Combined comparison executable](darwin/lang/hamming-kernel).

Levenshtein optimized reference: [SIMD C++](https://gist.github.com/can1357/e3ed79b1e56221e1588f693117c8c3c9), existing independently checked binary. Other optimized references: bit-parallel LCS, NEON embedding pairs, and rolling weighted alignment.

[Lang source](lang/) · [C references](c/)

## Linux · AMD EPYC 9V74

| Workload | Input | C (ms) | Opt C (ms) | Lang (ms) | Rounds |
|---|---|---:|---:|---:|---:|
| levenshtein | `levenshtein.txt` | 96.854 | — | 6.847 | 5 |
| lcs | `20 --generate 40 42` | 1.513 | 0.989 | 2.059 | 3 |
| embedding-pairs | `12 --generate 24 42` | 2.831 | — | 2.224 | 3 |
| weighted-alignment | `12 --generate 24 43` | 1.552 | 1.284 | 1.509 | 3 |
| lcs | `32512 --generate 65024 42` | 1,919.660 | 26.147 | 27.375 | 3 |
| embedding-pairs | `16384 --generate 32768 42` | 1,552.781 | — | 364.760 | 3 |
| weighted-alignment | `32768 --generate 65536 43` | 5,502.914 | 5,267.449 | 4,219.746 | 3 |

SIMD C++ and AArch64 NEON comparisons are not measured on this Linux run. Hamming is a separate kernel.

## Windows · Intel Core i7-10750H

| Workload | Input | C (ms) | Opt C (ms) | Lang (ms) | Rounds |
|---|---|---:|---:|---:|---:|
| levenshtein | `levenshtein.txt` | 91.870 | — | 11.499 | 3 |
| lcs | `20 --generate 40 42` | 6.713 | 7.443 | 9.685 | 3 |
| embedding-pairs | `12 --generate 24 42` | 6.901 | — | 9.154 | 3 |
| weighted-alignment | `12 --generate 24 43` | 8.101 | 7.066 | 9.615 | 3 |
| lcs | `32512 --generate 65024 42` | 2,384.592 | 27.448 | 30.639 | 3 |
| embedding-pairs | `16384 --generate 32768 42` | 1,013.114 | — | 265.483 | 3 |
| weighted-alignment | `32768 --generate 65536 43` | 4,482.813 | 4,203.949 | 3,200.245 | 3 |

SIMD C++ and AArch64 NEON comparisons were not measured on Windows.
