# Cache Optimizer - Bélády's Optimal Replacement Algorithm

## Overview

This implementation solves the problem of calculating the maximum number of cache hits possible given:
- A cache capacity `C` (number of items it can hold)
- A sequence of memory accesses `R` (vector of indices to be read in order)

The solution uses **Bélády's Algorithm** (also known as the optimal replacement policy), which achieves the theoretical maximum by having perfect knowledge of future accesses.

## The Problem

Given a cache that can store up to `C` values and a sequence `R` of array indices to access:
- When an accessed value is already in the cache → **cache hit**
- When an accessed value is not in the cache → **cache miss**
  - If cache has space, add the value
  - If cache is full, evict one value and add the new one

**Goal**: Maximize the number of cache hits using the optimal eviction strategy.

## Bélády's Algorithm

### The Optimal Strategy

When the cache is full and we need to evict an item, Bélády's algorithm evicts **the item that will not be needed for the longest time in the future**.

This is optimal because:
- Keeping items that will be used soon maximizes future hits
- Evicting items that won't be used (or will be used far in the future) minimizes lost opportunities

### Why It's Usually Impractical

In real-world systems, we cannot know future memory accesses. That's why practical algorithms use heuristics like:
- **LRU** (Least Recently Used) - evict the item used longest ago
- **LFU** (Least Frequently Used) - evict the least-accessed item
- **FIFO** (First In First Out) - evict the oldest item

However, in this problem, we have **complete knowledge** of the access sequence, making Bélády's algorithm feasible.

## Algorithm Walkthrough

### Example: C=1, R=[1, 2, 2, 3, 3, 1, 1]

Let's trace through with cache size 1:

| Step | Access | Cache Before | Action | Cache After | Hit? | Total Hits |
|------|--------|--------------|--------|-------------|------|------------|
| 0    | 1      | {}           | Add 1  | {1}         | No   | 0          |
| 1    | 2      | {1}          | Evict 1 (next @5), Add 2 | {2} | No | 0 |
| 2    | 2      | {2}          | Hit!   | {2}         | Yes  | 1          |
| 3    | 3      | {2}          | Evict 2 (never), Add 3 | {3} | No | 1 |
| 4    | 3      | {3}          | Hit!   | {3}         | Yes  | 2          |
| 5    | 1      | {3}          | Evict 3 (never), Add 1 | {1} | No | 2 |
| 6    | 1      | {1}          | Hit!   | {1}         | Yes  | 3          |

**Result: 3 cache hits**

### Example: C=2, R=[1, 2, 3, 2, 1]

With cache size 2:

| Step | Access | Cache Before | Action | Cache After | Hit? | Total Hits |
|------|--------|--------------|--------|-------------|------|------------|
| 0    | 1      | {}           | Add 1  | {1}         | No   | 0          |
| 1    | 2      | {1}          | Add 2  | {1, 2}      | No   | 0          |
| 2    | 3      | {1, 2}       | Evict 1 (next @4), Add 3 | {2, 3} | No | 0 |
| 3    | 2      | {2, 3}       | Hit!   | {2, 3}      | Yes  | 1          |
| 4    | 1      | {2, 3}       | Evict either (both never), Add 1 | {2, 1} | No | 1 |

**Result: 1 cache hit**

## Implementation Details

### Core Algorithm

```cpp
int max_cache_hits(int cache_size, const std::vector<int>& accesses)
```

**Algorithm Steps:**

1. **Initialization**
   - Create empty cache (using `unordered_set` for O(1) lookups)
   - Set hit counter to 0

2. **For each access in sequence:**
   - **If value is in cache:** Increment hit counter (cache hit)
   - **If value is not in cache:** (cache miss)
     - If cache has space: Add the value
     - If cache is full:
       - Find which cached item will be used furthest in the future
       - Evict that item
       - Add the new value

3. **Return total hits**

### Finding the Furthest-Future Item

For each item currently in cache:
- Scan forward through remaining accesses
- Find the next occurrence of this item
- Track which item has the furthest next use (or no future use)
- That's the item to evict

### Time Complexity

- **Worst case**: O(n² × C) where n = number of accesses, C = cache size
  - For each access: O(1) to check cache
  - For each miss when cache is full: O(C × n) to find furthest-future item
  - In practice, this is acceptable for the problem constraints

- **Space complexity**: O(C) for the cache storage

### Optimizations

The current implementation can be optimized by pre-computing a "next access" map, which would reduce time complexity to O(n × C). The basic version is kept for clarity.

## Building and Running

### Compile

```bash
cmake -B build -S .
cmake --build build --target cache_optimizer
```

### Run

```bash
./build/cache_optimizer
```

### Use in Your Code

```cpp
#include "cache_optimizer.h"

int main() {
    std::vector<int> accesses = {1, 2, 2, 3, 3, 1, 1};
    int cache_size = 1;
    
    int hits = cache::max_cache_hits(cache_size, accesses);
    std::cout << "Maximum cache hits: " << hits << std::endl;
    
    return 0;
}
```

## Test Cases Included

1. **Small cache** (C=1) with repeated accesses
2. **Zero cache** (C=0) - edge case
3. **Empty access sequence** - edge case
4. **Large cache** (larger than unique values)
5. **All identical accesses** - best case for hits
6. **Sequential access** - worst case (no hits)
7. **Realistic scenarios** with mixed patterns

## Theoretical Background

### Proof of Optimality

Bélády proved that this algorithm minimizes page faults (maximizes hits) by showing:

1. If an optimal algorithm would evict item X at time t
2. And X is needed before item Y (which we would evict)
3. Then we can swap those evictions without increasing faults
4. Therefore, evicting the furthest-future item is always optimal

### Comparison to Other Algorithms

| Algorithm | Type | Performance vs Optimal |
|-----------|------|------------------------|
| Bélády's (OPT) | Offline | 100% (optimal) |
| LRU | Online | ~90% in practice |
| LFU | Online | ~85% in practice |
| FIFO | Online | ~80% in practice |
| Random | Online | Varies significantly |

## Constraints

- All numbers (C, R[0], R[1], ...) are non-negative integers
- Values range from 0 to 1,000,000
- The implementation handles edge cases:
  - C = 0 (no cache)
  - Empty access sequence
  - Single element
  - Cache larger than number of unique accesses

## References

- Bélády, L. A. (1966). "A Study of Replacement Algorithms for Virtual-Storage Computer". IBM Systems Journal.
- This algorithm is also known as "MIN" or "OPT" in computer science literature

## License

Part of the learn-cpp-again project.