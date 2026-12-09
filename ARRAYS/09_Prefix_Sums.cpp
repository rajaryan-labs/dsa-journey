/*
 * Prefix sums and counting subarrays
 *
 * A prefix is the part of the array before a boundary. If prefix[r]
 * stores the sum of the first r elements, subtracting prefix[l] leaves
 * exactly the elements from index l through r - 1 (the range [l, r)).
 *
 *   values = [3, -2, -1, 1]
 *   r             0   1   2   3   4
 *   prefix[r]     0   3   1   0   1
 *
 * For repeated queries on a fixed array, build the prefix table once in
 * O(n) time and space. Each range sum then takes O(1) time.
 */
#include <cstddef>
#include <iostream>
#include <unordered_map>
#include <vector>

std::vector<long long> buildPrefixSums(const std::vector<int>& values) {
    std::vector<long long> prefix(values.size() + 1, 0);
    for (std::size_t i = 0; i < values.size(); ++i) {
        prefix[i + 1] = prefix[i] + values[i];
    }
    return prefix;
}

// How many non-empty subarrays sum to the target, allowing negative values?
// For a right boundary r, each earlier prefix[l] = prefix[r] - target
// gives one matching range [l, r). Keep the frequency of each earlier sum.
// Expected O(n) time with a hash map, O(n) extra space.
long long countSubarraysWithSum(const std::vector<int>& values, int target) {
    std::unordered_map<long long, long long> frequency{{0, 1}}; // boundary 0
    long long prefix = 0;
    long long count = 0;
    for (int value : values) {
        prefix += value;
        auto match = frequency.find(prefix - target);
        if (match != frequency.end()) {
            count += match->second;
        }
        ++frequency[prefix]; // Record r after counting so every match has l < r.
    }
    return count;
}

int main() {
    const std::vector<int> values{3, -2, -1, 1};
    const auto prefix = buildPrefixSums(values);
    std::cout << "Values = [3, -2, -1, 1]\n";
    std::cout << "Sum over [1, 3) = " << prefix[3] - prefix[1] << '\n';

    // Trace target 1. At r = 2, boundary 0 gives [0, 2).
    // At r = 4, both boundaries 0 and 3 have prefix 0. They give
    // [0, 4) and [3, 4). Storing only the distinct sums would miss one.
    std::cout << "Subarrays with sum 1 = " << countSubarraysWithSum(values, 1) << '\n';

    // For recall, list every non-empty range in [0, 0]. What would go wrong
    // if you recorded the current prefix before looking up a match?
    std::cout << "Subarrays with sum 0 in [0, 0] = "
              << countSubarraysWithSum({0, 0}, 0) << '\n';
    return 0;
}
