/*
 * LeetCode 347 - Top K Frequent Elements (Medium)
 * https://leetcode.com/problems/top-k-frequent-elements/
 *
 * Return the k distinct integers that occur most often in nums, in any order.
 * The answer is unique. Values inside the answer may have equal frequencies.
 *
 * 1 <= nums.size() <= 100000, -10000 <= nums[i] <= 10000
 * 1 <= k <= number of distinct values
 *
 * Let n be the input size and u the number of distinct values. The bounds
 * below assume average O(1) hash table operations and exclude the output.
 *
 * Method                   Time                        Auxiliary space
 * Repeated maximum scan    O(n + k*u)                  O(u)
 * Frequency sort           O(n + u log(u+1))           O(u)
 * Max-heap                 O(n + k log(u+1))           O(u)
 * Size-k min-heap          O(n + u log(k+1))           O(u)
 * Randomized quickselect   O(n + u) expected           O(u)
 *                          O(n + u*u) with worst-case pivot choices
 * Frequency buckets        O(n)                        O(n)
 */

#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <random>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

class Solution {
  using Entry = pair<int, int>;  // (frequency, value), ordered by frequency first

  static unordered_map<int, int> countValues(const vector<int>& nums) {
    unordered_map<int, int> counts;
    for (int value : nums) {
      ++counts[value];
    }
    return counts;
  }

  static vector<Entry> frequencyEntries(const vector<int>& nums) {
    auto counts = countValues(nums);
    vector<Entry> entries;
    entries.reserve(counts.size());
    for (const auto& item : counts) {
      entries.emplace_back(item.second, item.first);
    }
    return entries;
  }

  static vector<int> firstValues(const vector<Entry>& entries, int k) {
    vector<int> result;
    result.reserve(k);
    for (int i = 0; i < k; ++i) {
      result.push_back(entries[i].second);
    }
    return result;
  }

 public:
  // Select the most frequent remaining value once per round.
  vector<int> byRepeatedScan(const vector<int>& nums, int k) {
    auto entries = frequencyEntries(nums);
    vector<int> result;
    for (int i = 0; i < k; ++i) {
      auto best = max_element(entries.begin(), entries.end());
      result.push_back(best->second);
      *best = entries.back();
      entries.pop_back();
    }
    return result;
  }

  vector<int> bySorting(const vector<int>& nums, int k) {
    auto entries = frequencyEntries(nums);
    sort(entries.begin(), entries.end(), greater<Entry>());
    return firstValues(entries, k);
  }

  // Building the heap from the complete vector takes O(u).
  vector<int> byMaxHeap(const vector<int>& nums, int k) {
    priority_queue<Entry> candidates(less<Entry>{}, frequencyEntries(nums));
    vector<int> result;
    for (int i = 0; i < k; ++i) {
      result.push_back(candidates.top().second);
      candidates.pop();
    }
    return result;
  }

  // After each insertion, discard the lowest-ranked entry if the heap is full.
  vector<int> byMinHeap(const vector<int>& nums, int k) {
    priority_queue<Entry, vector<Entry>, greater<Entry>> best;
    for (const auto& item : countValues(nums)) {
      best.emplace(item.second, item.first);
      if (static_cast<int>(best.size()) > k) {
        best.pop();
      }
    }
    vector<int> result;
    while (!best.empty()) {
      result.push_back(best.top().second);
      best.pop();
    }
    return result;
  }

  vector<int> byQuickselect(const vector<int>& nums, int k) {
    auto entries = frequencyEntries(nums);
    static mt19937 generator(random_device{}());
    int left = 0;
    int right = static_cast<int>(entries.size()) - 1;
    const int target = k - 1;
    while (left < right) {
      const int pivot = entries[uniform_int_distribution<int>(left, right)(generator)].first;
      int equalBegin = left;
      int equalEnd = right;
      int i = left;
      while (i <= equalEnd) {
        if (entries[i].first > pivot) {
          swap(entries[i++], entries[equalBegin++]);
        } else if (entries[i].first < pivot) {
          swap(entries[i], entries[equalEnd--]);
        } else {
          ++i;
        }
      }
      // Higher frequencies precede the equal block. Once it contains the
      // kth position, the first k entries already form a valid answer.
      if (target < equalBegin) {
        right = equalBegin - 1;
      } else if (target > equalEnd) {
        left = equalEnd + 1;
      } else {
        break;
      }
    }
    return firstValues(entries, k);
  }

  // Every frequency is between 1 and n. Group values by that count, then
  // visit the groups from highest to lowest until k values have been read.
  vector<int> byBuckets(const vector<int>& nums, int k) {
    vector<vector<int>> buckets(nums.size() + 1);
    for (const auto& item : countValues(nums)) {
      buckets[item.second].push_back(item.first);
    }
    vector<int> result;
    result.reserve(k);
    for (int count = static_cast<int>(nums.size()); count > 0; --count) {
      for (int value : buckets[count]) {
        result.push_back(value);
        if (static_cast<int>(result.size()) == k) {
          return result;
        }
      }
    }
    return result;
  }

  vector<int> topKFrequent(vector<int>& nums, int k) {
    return byBuckets(nums, k);
  }
};

// Local driver. Submit class Solution and the includes to LeetCode.
int main() {
  struct Example {
    vector<int> nums;
    int k;
    vector<int> expected;  // Ascending for order-independent comparison
  };
  const vector<Example> examples = {
      {{1, 1, 1, 2, 2, 3}, 2, {1, 2}},
      {{1}, 1, {1}},
      {{1, 2, 1, 2, 1, 2, 3, 1, 3, 2}, 2, {1, 2}},
      {{-10000, 0, 10000, -10000, 10000}, 2, {-10000, 10000}},
      {{3, -1, 0}, 3, {-1, 0, 3}},
      {vector<int>(100000, -7), 1, {-7}},
  };
  using Method = vector<int> (Solution::*)(const vector<int>&, int);
  const vector<pair<const char*, Method>> methods = {
      {"Repeated scan", &Solution::byRepeatedScan}, {"Sorting", &Solution::bySorting},
      {"Max-heap", &Solution::byMaxHeap}, {"Min-heap", &Solution::byMinHeap},
      {"Quickselect", &Solution::byQuickselect}, {"Buckets", &Solution::byBuckets},
  };
  Solution solution;
  for (const auto& method : methods) {
    for (size_t i = 0; i < examples.size(); ++i) {
      const auto& example = examples[i];
      auto result = (solution.*method.second)(example.nums, example.k);
      sort(result.begin(), result.end());
      if (result != example.expected) {
        cerr << method.first << " failed case " << i + 1 << '\n';
        return 1;
      }
    }
    cout << method.first << " passed all " << examples.size() << " cases\n";
  }
}
