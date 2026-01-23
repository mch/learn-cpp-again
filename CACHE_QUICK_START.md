# Cache Optimizer - Quick Start Guide

## What is this?

A C++ implementation of **Bélády's Optimal Cache Replacement Algorithm** that calculates the maximum number of cache hits possible given:
- A cache capacity `C`
- A sequence of memory accesses `R`

## Quick Example

Given:
- Cache size: `1`
- Access sequence: `[1, 2, 2, 3, 3, 1, 1]`

The algorithm determines the maximum cache hits is **3** (the three consecutive pairs: 2-2, 3-3, 1-1).

## Build & Run

```bash
# Build the example
cmake -B build -S .
cmake --build build --target cache_example

# Run it
./build/cache_example
```

## Use in Your Code

### 1. Include the header

```cpp
#include "cache_optimizer.h"
```

### 2. Call the function

```cpp
#include "cache_optimizer.h"
#include <iostream>
#include <vector>

int main() {
    int cache_size = 2;
    std::vector<int> accesses = {1, 2, 3, 1, 2, 3};
    
    int hits = cache::max_cache_hits(cache_size, accesses);
    
    std::cout << "Maximum cache hits: " << hits << std::endl;
    // Output: Maximum cache hits: 2
    
    return 0;
}
```

## Modify the Example

Edit `src/cache_example.cpp`:

```cpp
int cache_size = 3;  // Change this
std::vector<int> accesses = {1, 2, 3, 4, 5};  // Change this
```

Then rebuild and run:

```bash
cmake --build build --target cache_example
./build/cache_example
```

## Run All Test Cases

```bash
cmake --build build --target cache_optimizer
./build/cache_optimizer
```

This runs 9 comprehensive test cases covering edge cases and realistic scenarios.

## How It Works

**Bélády's Algorithm** evicts the cache item that won't be needed for the longest time in the future. This is theoretically optimal because:

1. When cache is full and a new item is needed
2. Look at all items currently in cache
3. Find which one will be used furthest in the future (or never)
4. Evict that item
5. Add the new item

This maximizes cache hits because we keep items that will be needed soon.

## Key Points

- ✅ Gives the **theoretical maximum** number of cache hits
- ✅ Works because we have **complete knowledge** of future accesses
- ❌ Not practical in real systems (requires knowing the future)
- ✅ Useful as a **benchmark** to compare against practical algorithms (LRU, LFU, etc.)

## Files

- `include/cache_optimizer.h` - Header with the main function
- `src/cache_example.cpp` - Simple example you can modify
- `src/cache_optimizer.cpp` - Comprehensive test suite
- `CACHE_OPTIMIZER_README.md` - Detailed documentation

## API Reference

```cpp
namespace cache {
    int max_cache_hits(int cache_size, const std::vector<int>& accesses);
}
```

**Parameters:**
- `cache_size`: Maximum number of items the cache can hold
- `accesses`: Vector of values to access in order

**Returns:**
- Maximum number of cache hits possible

**Time Complexity:** O(n² × C) where n = accesses, C = cache size  
**Space Complexity:** O(C)

## Next Steps

- See `CACHE_OPTIMIZER_README.md` for detailed algorithm explanation
- Modify `src/cache_example.cpp` for your own test cases
- Run `./build/cache_optimizer` to see all test cases

---

**Happy caching! 🚀**