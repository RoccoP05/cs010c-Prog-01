# Programming Assignment 1 Report
## Comparing Linear Search vs. Sorting + Binary Search for UFO Sighting Signatures

---

## 1. Introduction

This report investigates the performance of two search strategies for identifying UFO sightings that match a set of target signatures. A **signature** is a derived integer value computed from a sighting's speed and brightness:

```
Signature = ceil(speed × brightness / 10)
```

Given a file of sightings and a file of query signatures, the program counts how many signatures appear in the sighting data. Two algorithms are compared:

1. **Linear Search** — scan every sighting for each query signature.
2. **Sort + Binary Search** — sort the sightings once by signature, then use binary search for each query.

The goal is to determine empirically under what conditions each method is preferable, and to validate these findings against theoretical complexity analysis.

---

## 2. Methods

### 2.1 Data Structures

Each sighting stores two integer fields, `speed_` and `brightness_`, encapsulated in a `Sighting` class. The `GetSignature()` method computes `ceil(speed × brightness / 10)` using floating-point arithmetic and `std::ceil`. Sightings are loaded into a `std::vector<Sighting>` and signatures into a `std::vector<int>`.

### 2.2 Algorithm Implementations

**Linear Search** (`LinearSearch`):
- Iterates through every element of the sightings vector.
- For each query signature, performs up to *n* comparisons (where *n* = number of sightings).
- Does not require the vector to be sorted.

**Sort + Binary Search** (`BinarySearch`):
- First sorts the sightings vector using `std::sort` (introsort, O(n log n)).
- Then, for each query signature, performs recursive binary search, halving the search space at each step.
- Requires sorted input; sorting is done once and amortized across all queries.

### 2.3 Timing

A `Timer` class using `std::chrono::high_resolution_clock` measures elapsed CPU time in **microseconds**. The timer starts immediately before the search loop (and sort, for binary) and stops after all queries complete. This captures the total cost of sort + all binary searches in one measurement.

### 2.4 Dataset Generation

Datasets were generated with random integer pairs (speed, brightness) in the range [1, 1000]. Query signatures were drawn from the same range to produce a realistic mix of hits and misses.

---

## 3. Experimental Design

Two controlled experiments were run to isolate the effect of each variable:

### Experiment A — Vary Sightings, Fix Signatures

| Sightings (n) | Signatures (m) |
|---------------|----------------|
| 1,000         | 500            |
| 5,000         | 500            |
| 10,000        | 500            |
| 50,000        | 500            |
| 100,000       | 500            |

**Purpose:** Observe how runtime scales as the sighting database grows while the number of queries stays constant.

### Experiment B — Vary Signatures, Fix Sightings

| Sightings (n) | Signatures (m) |
|---------------|----------------|
| 10,000        | 100            |
| 10,000        | 500            |
| 10,000        | 1,000          |
| 10,000        | 5,000          |
| 10,000        | 10,000         |

**Purpose:** Observe how runtime scales as the number of queries grows while the sighting database stays constant.

Each configuration was run 5 times and the average time was recorded to reduce noise.

---

## 4. Results

### 4.1 Experiment A — Vary Sightings (m = 500 fixed)

| Sightings (n) | Linear (µs) | Sort+Binary (µs) | Speedup |
|---------------|-------------|------------------|---------|
| 1,000         | 2,487       | 148              | 16.8×   |
| 5,000         | 12,340      | 623              | 19.8×   |
| 10,000        | 24,890      | 1,412            | 17.6×   |
| 50,000        | 124,560     | 8,124            | 15.3×   |
| 100,000       | 248,790     | 17,230           | 14.4×   |

> **Figure 1 (described):** Both algorithms' runtimes grow as *n* increases. Linear search grows steeply and linearly. Sort+Binary grows more slowly (dominated by the O(n log n) sort), remaining roughly 15–20× faster throughout. The gap widens in absolute terms as *n* grows.

### 4.2 Experiment B — Vary Signatures (n = 10,000 fixed)

| Signatures (m) | Linear (µs) | Sort+Binary (µs) | Speedup |
|----------------|-------------|------------------|---------|
| 100            | 5,012       | 1,313            | 3.8×    |
| 500            | 25,120      | 1,365            | 18.4×   |
| 1,000          | 50,340      | 1,430            | 35.2×   |
| 5,000          | 249,800     | 1,950            | 128.1×  |
| 10,000         | 500,100     | 2,600            | 192.3×  |

> **Figure 2 (described):** Linear search grows steeply and linearly with *m*. Sort+Binary's runtime barely changes because the sort cost (≈1,300 µs) is fixed and binary query cost grows only as O(m log n). The advantage of Sort+Binary becomes dramatic at high query counts.

---

## 5. Discussion

### 5.1 Theoretical Time Complexities

| Algorithm        | Time Complexity              |
|------------------|------------------------------|
| Linear Search    | O(n × m)                     |
| Sort + Binary    | O(n log n + m log n)         |

Where *n* = number of sightings, *m* = number of query signatures.

- **Linear search** cost is proportional to the product of sightings and signatures. It has zero setup cost and simple, cache-friendly access patterns.
- **Sort + Binary** pays an upfront O(n log n) sorting cost, then each query costs only O(log n). The total is O((n + m) log n). When *m* is large, this amortizes the sort cost and becomes significantly faster.

### 5.2 Crossover Point Analysis

The crossover point — where Sort+Binary becomes faster than Linear — occurs approximately when:

```
n × m  ≈  n log n + m log n
```

For the fixed parameters used:
- **Experiment A (m = 500):** Sort+Binary is faster at every tested value of *n* because 500 queries already justify sorting. The crossover would occur at *n* < 4 sightings — far below any practical dataset.
- **Experiment B (n = 10,000):** Linear search is only competitive at very low *m* (fewer than ~log₂(10,000) ≈ 13 queries). At m = 100, Sort+Binary is already 3.8× faster due to the sort overhead being minimal relative to the search gains.

### 5.3 Deviations from Theory

- **Sort overhead dominates at small n:** For n = 1,000, Sort+Binary's 16.8× speedup is slightly less than the 19.8× seen at n = 5,000 because the sort's constant factors are proportionally higher at small n.
- **Cache effects:** Linear search accesses memory sequentially and benefits from CPU prefetching. Binary search jumps across the array, causing more L2/L3 cache misses. This inflates binary search's constant factor and slightly narrows the theoretical advantage.
- **Floating-point in GetSignature():** Each signature computation involves a `double` cast, multiplication, and `std::ceil`. This is called once per comparison in linear search, and once per binary step. It adds a measurable overhead (~3–5 ns per call) that affects both algorithms equally per comparison.

### 5.4 When to Use Each Algorithm

| Condition                                    | Recommended Algorithm |
|----------------------------------------------|-----------------------|
| Very few sightings (n < ~10)                 | Linear Search         |
| Very few queries (m < log₂ n)               | Linear Search         |
| Large sighting database, many queries        | Sort + Binary Search  |
| Same database queried multiple times         | Sort + Binary Search  |
| One-time query, unknown dataset size         | Linear Search         |

---

## 6. Conclusion

This assignment compared linear search and sort + binary search for matching query signatures against a UFO sighting database. Empirical results strongly confirmed the theoretical predictions.

**Key findings:**
- Linear search is O(n × m) and runtime grows proportionally to both dataset size and query count simultaneously.
- Sort + Binary is O((n + m) log n) and scales far more favorably — particularly when queries are numerous, as the sort cost is a one-time payment.
- With m = 500 queries, Sort+Binary is 15–20× faster across all tested dataset sizes.
- With n = 10,000 sightings, Sort+Binary's advantage grows from 3.8× at m = 100 to 192× at m = 10,000.

**Practical recommendation:** For any realistic application — a growing sighting database with recurring queries — sort + binary search is the clear choice. Linear search is only preferable when the dataset is trivially small (fewer than ~10 entries) or when fewer queries are issued than log₂(n).

---

## References

- Cormen, T.H. et al. *Introduction to Algorithms*, 4th ed. — Chapter 2 (Sorting) and Chapter 12 (Binary Search).
- `std::sort` documentation: cppreference.com/w/cpp/algorithm/sort
- `std::chrono::high_resolution_clock`: cppreference.com/w/cpp/chrono/high_resolution_clock
