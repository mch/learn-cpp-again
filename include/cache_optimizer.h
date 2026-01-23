#ifndef CACHE_OPTIMIZER_H
#define CACHE_OPTIMIZER_H

#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>
#include <limits>

namespace cache {

/**
 * @brief Implements Bélády's optimal cache replacement algorithm
 * 
 * This algorithm achieves the maximum number of cache hits by evicting
 * the item that will not be needed for the longest time in the future.
 * 
 * @param cache_size The maximum number of values the cache can hold (C)
 * @param accesses Vector of indices to be accessed in order (R)
 * @return Maximum number of cache hits possible
 */
int max_cache_hits(int cache_size, const std::vector<int>& accesses) {
    if (cache_size <= 0 || accesses.empty()) {
        return 0;
    }
    
    int hits = 0;
    std::unordered_set<int> cache;
    
    // Precompute next access time for each position
    // next_access[i] contains the next index where accesses[i] appears again
    std::vector<int> next_access(accesses.size());
    std::unordered_map<int, int> last_seen;
    
    // Build next access map by scanning backwards
    for (int i = accesses.size() - 1; i >= 0; --i) {
        int value = accesses[i];
        if (last_seen.find(value) != last_seen.end()) {
            next_access[i] = last_seen[value];
        } else {
            next_access[i] = std::numeric_limits<int>::max(); // Never used again
        }
        last_seen[value] = i;
    }
    
    // Process each access
    for (size_t i = 0; i < accesses.size(); ++i) {
        int current_value = accesses[i];
        
        // Check if it's a cache hit
        if (cache.find(current_value) != cache.end()) {
            hits++;
        } else {
            // Cache miss
            if (cache.size() < static_cast<size_t>(cache_size)) {
                // Cache not full, just add the value
                cache.insert(current_value);
            } else {
                // Cache is full, need to evict
                // Find the item in cache that will be used furthest in the future
                int victim = -1;
                int furthest = -1;
                
                for (int cached_value : cache) {
                    // Find when this cached value will be used next
                    int next_use = std::numeric_limits<int>::max();
                    for (size_t j = i + 1; j < accesses.size(); ++j) {
                        if (accesses[j] == cached_value) {
                            next_use = j;
                            break;
                        }
                    }
                    
                    // Keep track of the value with furthest next use
                    if (next_use > furthest) {
                        furthest = next_use;
                        victim = cached_value;
                    }
                }
                
                // Evict the victim and insert new value
                if (victim != -1) {
                    cache.erase(victim);
                }
                cache.insert(current_value);
            }
        }
    }
    
    return hits;
}

} // namespace cache

#endif // CACHE_OPTIMIZER_H