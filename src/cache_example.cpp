#include "cache_optimizer.h"
#include <iostream>
#include <vector>

int main() {
    // Example usage of the cache optimizer
    
    // Define cache size and access pattern
    int cache_size = 1;
    std::vector<int> accesses = {1, 2, 2, 3, 3, 1, 1};
    
    // Calculate maximum cache hits
    int max_hits = cache::max_cache_hits(cache_size, accesses);
    
    // Display results
    std::cout << "Cache Configuration:" << std::endl;
    std::cout << "  Cache size: " << cache_size << std::endl;
    std::cout << "  Access sequence: [";
    for (size_t i = 0; i < accesses.size(); ++i) {
        std::cout << accesses[i];
        if (i < accesses.size() - 1) {
            std::cout << ", ";
        }
    }
    std::cout << "]" << std::endl;
    std::cout << std::endl;
    std::cout << "Results:" << std::endl;
    std::cout << "  Total accesses: " << accesses.size() << std::endl;
    std::cout << "  Maximum cache hits: " << max_hits << std::endl;
    std::cout << "  Cache misses: " << (accesses.size() - max_hits) << std::endl;
    std::cout << "  Hit rate: " << (100.0 * max_hits / accesses.size()) << "%" << std::endl;
    
    return 0;
}