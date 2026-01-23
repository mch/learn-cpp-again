#include "cache_optimizer.h"
#include <iostream>
#include <vector>
#include <cassert>

using namespace cache;

void print_test_case(int cache_size, const std::vector<int>& accesses, int expected = -1) {
    int result = max_cache_hits(cache_size, accesses);
    
    std::cout << "Cache size: " << cache_size << std::endl;
    std::cout << "Accesses: [";
    for (size_t i = 0; i < accesses.size(); ++i) {
        std::cout << accesses[i];
        if (i < accesses.size() - 1) std::cout << ", ";
    }
    std::cout << "]" << std::endl;
    std::cout << "Maximum cache hits: " << result << std::endl;
    
    if (expected != -1) {
        if (result == expected) {
            std::cout << "✓ Test PASSED" << std::endl;
        } else {
            std::cout << "✗ Test FAILED (expected " << expected << ")" << std::endl;
        }
    }
    std::cout << std::endl;
}

int main() {
    std::cout << "=== Bélády's Optimal Cache Replacement Algorithm ===" << std::endl;
    std::cout << std::endl;
    
    // Test case 1: Example from problem description
    std::cout << "Test 1: Small cache with repeated accesses" << std::endl;
    print_test_case(1, {1, 2, 2, 3, 3, 1, 1}, 3);
    
    // Test case 2: Cache size 0
    std::cout << "Test 2: Cache size 0 (no cache)" << std::endl;
    print_test_case(0, {1, 2, 3, 4, 5}, 0);
    
    // Test case 3: Empty accesses
    std::cout << "Test 3: Empty access sequence" << std::endl;
    print_test_case(5, {}, 0);
    
    // Test case 4: Cache larger than unique values
    std::cout << "Test 4: Cache larger than unique values" << std::endl;
    print_test_case(10, {1, 2, 3, 1, 2, 3, 1, 2, 3}, 6);
    
    // Test case 5: All same values
    std::cout << "Test 5: All same values (all hits after first)" << std::endl;
    print_test_case(1, {5, 5, 5, 5, 5}, 4);
    
    // Test case 6: Cache size 2 with pattern
    std::cout << "Test 6: Cache size 2 with access pattern" << std::endl;
    print_test_case(2, {1, 2, 3, 1, 2, 3}, 2);
    
    // Test case 7: Larger cache, realistic scenario
    std::cout << "Test 7: Realistic scenario" << std::endl;
    print_test_case(3, {1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5}, 5);
    
    // Test case 8: Sequential access (worst case)
    std::cout << "Test 8: Sequential access (no repeated values)" << std::endl;
    print_test_case(5, {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 0);
    
    // Test case 9: Demonstrating optimal eviction
    std::cout << "Test 9: Demonstrating optimal eviction strategy" << std::endl;
    // With cache size 2: [1,2,3,2,1]
    // - Access 1: miss, cache = {1}
    // - Access 2: miss, cache = {1,2}
    // - Access 3: miss, evict 3 (furthest future use), cache = {1,2} -> {2,3}? 
    //   Actually, we need to evict something. 1 is used at position 4, 2 at position 3
    //   So evict 1 (furthest), cache = {2,3}
    // Wait, let me recalculate...
    // - Access 1 (pos 0): miss, cache = {1}, hits = 0
    // - Access 2 (pos 1): miss, cache = {1,2}, hits = 0
    // - Access 3 (pos 2): miss, need evict. Next: 1@4, 2@3. Evict 1. cache = {2,3}, hits = 0
    // - Access 2 (pos 3): hit! cache = {2,3}, hits = 1
    // - Access 1 (pos 4): miss, need evict. Next: 2@never, 3@never. Evict either. hits = 1
    print_test_case(2, {1, 2, 3, 2, 1}, 1);
    
    std::cout << "=== All tests completed ===" << std::endl;
    
    return 0;
}