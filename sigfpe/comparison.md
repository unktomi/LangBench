# SIGFPE: Lang vs Haskell

Median whole-process runtime. Append `--repeat N` using the repetition count shown. Ratios above 1× favor Lang.

## macOS · Apple M2 Ultra

| Workload | Runtime input | Repetitions | Haskell (ms) | Lang (ms) | Haskell ÷ Lang | Rounds |
|---|---|---:|---:|---:|---:|---:|
| `running-totals` | `1 2 3 4` | 20,000,000 | 1,129.391 | 5.118 | 220.67× | 3 |
| `circular-blur` | `220 23 132 212 0` | 20,000,000 | 1,131.673 | 5.669 | 199.63× | 3 |
| `weighted-dictionary` | `135 -128 27 79 1 1` | 20,000,000 | 2,364.985 | 5.607 | 421.76× | 3 |
| `series-composition` | `43 -23 17 19` | 5,000,000 | 1,054.698 | 7.043 | 149.74× | 3 |
| `weather-paths` | `35 90 70 40 30 60 20 70` | 3,000,000 | 3,281.863 | 10.721 | 306.12× | 3 |
| `free-trace` | `2048 -1024 33 17` | 20,000,000 | 1,429.140 | 3.740 | 382.11× | 3 |
| `flag-flow` | `65536 32768 -127 0 1 0` | 20,000,000 | 699.394 | 4.495 | 155.58× | 3 |

## Linux · AMD EPYC 9V74

Haskell references are the unchanged shipped Linux binaries, not newly rebuilt.

| Workload | Runtime input | Reps | Haskell (ms) | Lang (ms) | Haskell ÷ Lang | Rounds |
|---|---|---:|---:|---:|---:|---:|
| `running-totals` | `1 2 3 4` | 20,000,000 | 1,382.556 | 2.046 | 675.90× | 3 |
| `circular-blur` | `220 23 132 212 0` | 20,000,000 | 1,482.174 | 2.541 | 583.30× | 3 |
| `weighted-dictionary` | `135 -128 27 79 1 1` | 20,000,000 | 2,753.529 | 1.907 | 1,443.93× | 3 |
| `series-composition` | `43 -23 17 19` | 5,000,000 | 1,322.259 | 1.383 | 955.99× | 3 |
| `weather-paths` | `35 90 70 40 30 60 20 70` | 3,000,000 | 3,902.219 | 1.434 | 2,720.53× | 3 |
| `free-trace` | `2048 -1024 33 17` | 20,000,000 | 1,601.832 | 1.507 | 1,063.24× | 3 |
| `flag-flow` | `65536 32768 -127 0 1 0` | 20,000,000 | 831.901 | 1.490 | 558.16× | 3 |

## Windows · Intel Core i7-10750H

Haskell references are the unchanged shipped Windows binaries, not newly rebuilt.

| Workload | Runtime input | Reps | Haskell (ms) | Lang (ms) | Haskell ÷ Lang | Rounds |
|---|---|---:|---:|---:|---:|---:|
| `running-totals` | `1 2 3 4` | 20,000,000 | 1,412.296 | 11.044 | 127.88× | 3 |
| `circular-blur` | `220 23 132 212 0` | 20,000,000 | 1,417.806 | 10.343 | 137.08× | 3 |
| `weighted-dictionary` | `135 -128 27 79 1 1` | 20,000,000 | 2,519.270 | 9.347 | 269.54× | 3 |
| `series-composition` | `43 -23 17 19` | 5,000,000 | 1,183.602 | 9.530 | 124.19× | 3 |
| `weather-paths` | `35 90 70 40 30 60 20 70` | 3,000,000 | 4,301.654 | 9.895 | 434.71× | 3 |
| `free-trace` | `2048 -1024 33 17` | 20,000,000 | 1,416.341 | 10.433 | 135.76× | 3 |
| `flag-flow` | `65536 32768 -127 0 1 0` | 20,000,000 | 769.585 | 10.348 | 74.37× | 3 |

## macOS · Blood vs Kan

Same listed runtime inputs; five alternating whole-process rounds with exact output and status. Blood 0.0.19 (`--opt 3`).

| Workload | Blood (ms) | Kan (ms) | Blood ÷ Kan |
|---|---:|---:|---:|
| `running-totals` | 38.909 | 5.806 | 6.70× |
| `circular-blur` | 47.460 | 5.920 | 8.02× |
| `weighted-dictionary` | 52.589 | 9.444 | 5.57× |
| `series-composition` | 21.227 | 7.116 | 2.98× |
| `weather-paths` | 27.128 | 5.183 | 5.23× |
| `free-trace` | 44.103 | 4.917 | 8.97× |
| `flag-flow` | 43.105 | 4.719 | 9.13× |
