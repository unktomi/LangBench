# BBTree

Median runtime in ms. All inputs are runtime data; Rust is BBTree-unsync 0.2.2, not std BTreeMap.

## macOS · Apple M2 Ultra

Individual operations: 1M operations each, measured inside the process (setup excluded).

| Workload | Lang | Rust | Blood | Rounds |
|---|---:|---:|---:|---:|
| `random_insert` | 35.771 | 129.594 | 200.028 | 5 |
| `sequential_insert` | 2.677 | 9.684 | 8.170 | 5 |
| `get_hit` | 53.572 | 101.804 | 144.149 | 5 |
| `get_miss` | 29.559 | 68.744 | 120.861 | 5 |
| `iterate` | 0.308 | 2.236 | 1.898 | 5 |

Combined insertion, iteration, hits and misses; whole-process runtime including startup.

| Bindings | Probes each | Fold | Codata | Rust | Blood | Rounds |
|---:|---:|---:|---:|---:|---:|---:|
| 1K | 10K | 4.437 | 4.331 | 4.496 | 4.928 | 5 |
| 1K | 1M | 12.709 | 12.939 | 29.720 | 57.569 | 5 |
| 1M | 1M | 190.825 | 192.223 | 311.214 | 496.800 | 5 |

## Linux · AMD EPYC 9V74

Individual operations: 1M operations each, measured inside the process (setup excluded).

| Workload | Lang | Rust | Blood | Rounds |
|---|---:|---:|---:|---:|
| `random_insert` | 146.766 | 288.212 | 590.555 | 5 |
| `sequential_insert` | 10.123 | 13.884 | 21.103 | 5 |
| `get_hit` | 180.972 | 395.807 | 408.438 | 5 |
| `get_miss` | 100.198 | 253.533 | 377.219 | 5 |
| `iterate` | 1.915 | 5.207 | 4.499 | 5 |

Combined insertion, iteration, hits and misses; whole-process runtime including startup.

| Bindings | Probes each | Fold | Codata | Rust | Blood | Rounds |
|---:|---:|---:|---:|---:|---:|---:|
| 1K | 10K | 3.254 | 3.508 | 3.236 | 3.077 | 5 |
| 1K | 1M | 59.493 | 52.746 | 51.986 | 132.808 | 5 |
| 1M | 1M | 938.008 | 754.228 | 1,046.028 | 1,498.918 | 5 |

## Windows · Intel Core i7-10750H

Individual operations: 1M operations each, measured inside the process (setup excluded).

| Workload | Lang | Rust | Blood | Rounds |
|---|---:|---:|---:|---:|
| `random_insert` | 78.981 | 156.772 | — | 5 |
| `sequential_insert` | 5.082 | 14.948 | — | 5 |
| `get_hit` | 87.385 | 207.825 | — | 5 |
| `get_miss` | 49.648 | 188.897 | — | 5 |
| `iterate` | 2.562 | 2.678 | — | 5 |

Combined insertion, iteration, hits and misses; whole-process runtime including startup.

| Bindings | Probes each | Fold | Codata | Rust | Blood | Rounds |
|---:|---:|---:|---:|---:|---:|---:|
| 1K | 10K | 10.716 | 11.323 | 10.333 | — | 5 |
| 1K | 1M | 47.452 | 47.418 | 65.268 | — | 5 |
| 1M | 1M | 354.146 | 350.814 | 473.339 | — | 5 |

Blood 0.0.19 has no native Windows toolchain release; it was not measured on Windows.

Individual data follows the upstream `bbtree-bench` Uint64 datasets. Combined tests read identical little-endian inputs, using the `all 1` replay path. Outputs match exactly.

[Lang source](lang/) · [Rust references](rust/) · [Blood port](blood/) · [Timed operations](timed/)
