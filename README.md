# Multithreaded Perfect Number Checker

A C program that uses POSIX threads (`pthreads`) to determine whether a given number **N** is a **perfect number** — that is, whether the sum of all its proper divisors equals N.

Repository name: `multithreaded-perfect-number-checker`

License: MIT — see `LICENSE` file included in this repository.

> **Examples of perfect numbers:** 6 (1+2+3), 28 (1+2+4+7+14), 496, 8128

---

## Files

```
perfect_num.c   — Main source file
README.md       — This file
```

---

## Prerequisites

| Requirement | Notes |
|---|---|
| GCC (or any C99-compatible compiler) | `sudo apt install gcc` on Debian/Ubuntu |
| POSIX threads (`pthreads`) | Included in glibc on Linux; use `-lpthread` flag |
| Math library (`libm`) | Included in glibc; use `-lm` flag for `sqrt()` |

---

## Compilation

```bash
gcc perfect_num.c
```

---

## Usage

```bash
./a.out <N> <threads>
```

| Argument | Description |
|---|---|
| `<N>` | The integer to test (must be > 1) |
| `<threads>` | Number of threads to use (must be > 0) |

> **Note:** If the number of threads exceeds `floor(sqrt(N))`, the program automatically clamps it down to avoid creating empty or overlapping work ranges.

---

## Example Runs

```bash
# Perfect numbers
./a.out 6 2
# Sum of divisors: 6
# 6 is a Perfect Number

./a.out 28 4
# Sum of divisors: 28
# 28 is a Perfect Number

./a.out 496 8
# Sum of divisors: 496
# 496 is a Perfect Number

# Not a perfect number
./a.out 100 4
# Sum of divisors: 117
# 100 is Not a Perfect Number

# Invalid input
./a.out 1 1
# Not a Perfect Number (N must be > 1 and threads > 0)
```

---

## How It Works

### 1. Input Parsing
The main process reads `N` and `P` (thread count) from the command line and validates them.

### 2. Search Space Optimization
Instead of checking all numbers from 1 to N, the program searches only from **1 to sqrt(N)**. For every divisor `i` found, its complementary divisor `N/i` is automatically included — cutting the work from O(N) to **O(sqrt(N))**.

### 3. Thread Partitioning
The range `[1, floor(sqrt(N))]` is split into `P` equal chunks. Each thread is assigned a disjoint sub-range so no two threads ever work on the same number:

```
Thread 0: [1,        chunk]
Thread 1: [chunk+1,  2*chunk]
...
Thread P-1: [...,    floor(sqrt(N))]   ← absorbs any leftover
```

### 4. Parallel Divisor Search (each thread)
Each thread independently:
- Iterates over its assigned range
- Checks if `N % i == 0`
- If yes, adds both `i` and `N/i` to a **local sum** (guarding against double-counting when `i == N/i`, and excluding `N` itself)

### 5. Synchronization
When a thread finishes, it acquires the **mutex lock** once and adds its local sum to the shared `global_sum`. Locking only once per thread (not once per divisor) keeps contention minimal.

```c
pthread_mutex_lock(&lock);
    global_sum += local_sum;
pthread_mutex_unlock(&lock);
```

### 6. Result Evaluation
The main thread calls `pthread_join()` on all threads (barrier synchronization), then checks:

```
if (global_sum == N)  →  Perfect Number
else                  →  Not a Perfect Number
```

---

## Synchronization Primitive Used

| Primitive | Usage |
|---|---|
| `pthread_mutex_t lock` | Protects `global_sum` during accumulation |
| `pthread_join()` | Main thread waits for all worker threads to finish before reading the result |

---

## Edge Cases Handled

| Case | Behaviour |
|---|---|
| `N <= 1` or `threads <= 0` | Prints error message, exits cleanly |
| `threads > floor(sqrt(N))` | Thread count is clamped to `floor(sqrt(N))` |
| `i == 0` in range | Skipped (division-by-zero guard) |
| `N/i == i` (perfect square) | Pair is not double-counted |
| `N/i == N` | `N` itself is excluded from its own divisor sum |

---

## Complexity

| Metric | Value |
|---|---|
| Time (1 thread) | O(sqrt(N)) |
| Time (P threads) | O(sqrt(N) / P) |
| Space | O(P) |
| Mutex acquisitions | P (one per thread) |

---


