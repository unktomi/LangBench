# Skeptic benchmarks

Median runtime in ms, including startup. Matched runs use the same inputs and outputs. Ratios above 1× favor Lang.

## macOS · Apple M2 Ultra

| Workload | Runtime input | C -O3 (ms) | Lang (ms) | C -O3 ÷ Lang | Rounds |
|---|---|---:|---:|---:|---:|
| `static-vm` | `160000000 42` | 708.734 | 705.219 | 1.00× | 3 |
| `lcs` | `20 --generate 40 42` | 3.674 | 3.645 | 1.01× | 3 |
| `convolution` | `49152 --generate 98304 42` | 817.693 | 57.232 | 14.29× | 3 |
| `convolution` | `65536 --generate 131072 42` | 1,399.982 | 57.240 | 24.46× | 3 |
| `embedding-pairs` | `12 --generate 24 42` | 3.699 | 3.790 | 0.98× | 3 |
| `weighted-alignment` | `12 --generate 24 43` | 3.250 | 3.775 | 0.86× | 3 |
| `lcs` | `32512 --generate 65024 42` | 2,045.557 | 19.874 | 102.93× | 3 |
| `embedding-pairs` | `16384 --generate 32768 42` | 1,253.993 | 454.223 | 2.76× | 3 |
| `weighted-alignment` | `32768 --generate 65536 43` | 1,765.667 | 1,905.562 | 0.93× | 3 |

## Linux · AMD EPYC 9V74

| Workload | Runtime input | C -O3 (ms) | Lang (ms) | C -O3 ÷ Lang | Rounds |
|---|---|---:|---:|---:|---:|
| `static-vm` | `160000000 42` | 760.797 | 767.014 | 0.99× | 3 |
| `lcs` | `20 --generate 40 42` | 1.158 | 2.042 | 0.57× | 3 |
| `convolution` | `49152 --generate 98304 42` | 1,296.922 | 103.480 | 12.53× | 3 |
| `convolution` | `65536 --generate 131072 42` | 2,417.983 | 93.389 | 25.89× | 3 |
| `embedding-pairs` | `12 --generate 24 42` | 1.881 | 2.750 | 0.68× | 3 |
| `weighted-alignment` | `12 --generate 24 43` | 4.329 | 3.961 | 1.09× | 3 |
| `lcs` | `32512 --generate 65024 42` | 2,409.693 | 36.663 | 65.73× | 3 |
| `embedding-pairs` | `16384 --generate 32768 42` | 1,461.952 | 294.294 | 4.97× | 3 |
| `weighted-alignment` | `32768 --generate 65536 43` | 5,534.826 | 4,574.625 | 1.21× | 3 |

## Windows · Intel Core i7-10750H

| Workload | Runtime input | C -O3 (ms) | Lang (ms) | C -O3 ÷ Lang | Rounds |
|---|---|---:|---:|---:|---:|
| `static-vm` | `160000000 42` | 522.433 | 524.108 | 1.00× | 3 |
| `lcs` | `20 --generate 40 42` | 7.202 | 8.823 | 0.82× | 3 |
| `convolution` | `49152 --generate 98304 42` | 1,164.748 | 66.234 | 17.59× | 3 |
| `convolution` | `65536 --generate 131072 42` | 2,078.949 | 68.625 | 30.29× | 3 |
| `embedding-pairs` | `12 --generate 24 42` | 6.962 | 9.292 | 0.75× | 3 |
| `weighted-alignment` | `12 --generate 24 43` | 7.102 | 8.334 | 0.85× | 3 |
| `lcs` | `32512 --generate 65024 42` | 2,424.406 | 29.521 | 82.13× | 3 |
| `embedding-pairs` | `16384 --generate 32768 42` | 1,007.432 | 262.507 | 3.84× | 3 |
| `weighted-alignment` | `32768 --generate 65536 43` | 4,462.013 | 3,133.088 | 1.42× | 3 |
