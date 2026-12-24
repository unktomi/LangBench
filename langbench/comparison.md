# LangBench

Median runtime in ms, including startup. Matched runs use the same inputs and outputs. Ratios above 1× favor Lang. Lang uses LLVM unless otherwise noted.

## macOS · Apple M2 Ultra

| Workload | Runtime input | C -O3 (ms) | Lang (ms) | C -O3 ÷ Lang | Rounds |
|---|---|---:|---:|---:|---:|
| `ackermann` | `3 12` | 660.492 | 5.150 | 128.26× | 3 |
| `ackermann` | `3 13` | 2,639.981 | 4.366 | 604.70× | 3 |
| `gibonacci` | `2 3 45` | 3.716 | 4.112 | 0.90× | 3 |
| `hanoi-fixed` | `31` | 4.090 | 3.560 | 1.15× | 3 |
| `iterate` | `5000000000 3 5 7` | 5,094.423 | 4.916 | 1,036.25× | 3 |
| `pair-energy` | `--generate 131072 42` | 5,711.304 | 4.544 | 1,257.00× | 3 |
| `recurrence` | `44 2 3` | 3.678 | 4.243 | 0.87× | 3 |
| `sorted-first` | `--generate 240000 42` | 5,507.651 | 5.062 | 1,088.04× | 3 |
| `sorted_k` | `0 --generate 240000 42` | 6,035.949 | 6.235 | 968.02× | 3 |
| `sorted_k` | `120000 --generate 240000 42` | 5,478.502 | 12.891 | 424.98× | 3 |
| `sorted_k` | `239999 --generate 240000 42` | 5,423.040 | 5.348 | 1,013.96× | 3 |
| `string-length` | `65536` | 336.816 | 4.629 | 72.75× | 5 |
| `fibers-dynamic` | `8388608` | 31.739 | 4.192 | 7.57× | 5 |
| `inversion-count` | `--generate 131072 42` | 820.947 | 9.259 | 88.66× | 3 |

## Linux · AMD EPYC 9V74

| Workload | Runtime input | C -O3 (ms) | Lang (ms) | C -O3 ÷ Lang | Rounds |
|---|---|---:|---:|---:|---:|
| `ackermann` | `3 12` | 697.206 | 2.618 | 266.35× | 3 |
| `ackermann` | `3 13` | 2,809.623 | 2.767 | 1,015.28× | 3 |
| `gibonacci` | `2 3 45` | 1.913 | 2.143 | 0.89× | 3 |
| `hanoi-fixed` | `31` | 1.939 | 2.911 | 0.67× | 3 |
| `iterate` | `5000000000 3 5 7` | 6,673.889 | 1.880 | 3,550.59× | 3 |
| `pair-energy` | `--generate 131072 42` | 6,508.525 | 2.139 | 3,042.67× | 3 |
| `recurrence` | `44 2 3` | 0.923 | 1.456 | 0.63× | 3 |
| `sorted-first` | `--generate 240000 42` | 4,955.623 | 3.030 | 1,635.33× | 3 |
| `sorted_k` | `0 --generate 240000 42` | 4,607.412 | 2.296 | 2,006.80× | 3 |
| `sorted_k` | `120000 --generate 240000 42` | 4,858.640 | 14.883 | 326.45× | 3 |
| `sorted_k` | `239999 --generate 240000 42` | 5,201.377 | 3.342 | 1,556.60× | 3 |
| `string-length` | `65536` | 445.533 | 1.603 | 277.94× | 5 |
| `fibers-dynamic` | `8388608` | 362.198 | 3.018 | 120.03× | 3 |
| `inversion-count` | `--generate 131072 42` | 3,052.419 | 17.066 | 178.86× | 3 |

## Windows · Intel Core i7-10750H

| Workload | Runtime input | C -O3 (ms) | Lang (ms) | C -O3 ÷ Lang | Rounds |
|---|---|---:|---:|---:|---:|
| `ackermann` | `3 12` | 660.517 | 10.046 | 65.75× | 3 |
| `ackermann` | `3 13` | 2,465.620 | 9.840 | 250.58× | 3 |
| `gibonacci` | `2 3 45` | 6.947 | 8.989 | 0.77× | 3 |
| `hanoi-fixed` | `31` | 6.857 | 8.768 | 0.78× | 3 |
| `iterate` | `5000000000 3 5 7` | 4,758.471 | 9.693 | 490.91× | 3 |
| `pair-energy` | `--generate 131072 42` | 7,550.353 | 13.333 | 566.31× | 3 |
| `recurrence` | `44 2 3` | 9.083 | 11.637 | 0.78× | 3 |
| `sorted-first` | `--generate 240000 42` | 5,917.511 | 10.328 | 572.95× | 3 |
| `sorted_k` | `0 --generate 240000 42` | 5,739.188 | 10.021 | 572.69× | 3 |
| `sorted_k` | `120000 --generate 240000 42` | 5,529.031 | 20.021 | 276.16× | 3 |
| `sorted_k` | `239999 --generate 240000 42` | 5,666.490 | 11.373 | 498.25× | 3 |
| `string-length` | `65536` | 260.211 | 8.573 | 30.35× | 3 |
| `fibers-dynamic` | `8388608` | 139.367 | 9.919 | 14.05× | 3 |
| `inversion-count` | `--generate 131072 42` | 2,812.931 | 16.303 | 172.54× | 3 |
