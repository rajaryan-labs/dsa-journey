/*
 * LeetCode 215. Kth Largest Element in an Array (Medium)
 * https://leetcode.com/problems/kth-largest-element-in-an-array/
 *
 * Problem:
 *   Given an integer array nums and an integer k, return the kth largest
 *   element. It is the kth largest in sorted order, not the kth distinct one.
 *   Follow-up: can you solve it without sorting?
 *
 * Constraints:
 *   1 <= k <= nums.length <= 100000
 *   -10000 <= nums[i] <= 10000
 *
 * Complexity (n = array size, R = size of the value range = 20001)
 *
 *   Method            Time                 Extra space
 *   ----------------  -------------------  -----------
 *   1. Sorting        O(n log n)           O(log n)
 *   2. Max-heap       O(n + k log n)       O(n)
 *   3. Min-heap       O(n log k)           O(k)
 *   4. Counting       O(n + R)             O(R)
 *   5. Quickselect    O(n) average,        O(1)
 *                     O(n^2) worst case
 */

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

class Solution {
 public:
  // Method 1: Sort from largest to smallest.
  // The kth largest is then at index k - 1.
  int bySorting(vector<int>& nums, int k) {
    sort(nums.rbegin(), nums.rend());
    return nums[k - 1];
  }

  // Method 2: Put everything in a max-heap (largest on top).
  // Remove the top k - 1 times; the next top is the answer.
  int byMaxHeap(vector<int>& nums, int k) {
    priority_queue<int> maxHeap(nums.begin(), nums.end());
    for (int i = 1; i < k; i++) {
      maxHeap.pop();
    }
    return maxHeap.top();
  }

  // Method 3: Keep only the k largest values in a min-heap.
  // The smallest of those k (the top) is the kth largest.
  int byMinHeap(vector<int>& nums, int k) {
    priority_queue<int, vector<int>, greater<int>> minHeap;
    for (int x : nums) {
      minHeap.push(x);
      if ((int)minHeap.size() > k) {
        minHeap.pop();  // drop the smallest
      }
    }
    return minHeap.top();
  }

  // Method 4: Count how often each value appears,
  // then walk from the largest value down until k elements are covered.
  int byCounting(vector<int>& nums, int k) {
    const int OFFSET = 10000;  // shifts negative values to valid indices
    vector<int> count(2 * OFFSET + 1, 0);
    for (int x : nums) {
      count[x + OFFSET]++;
    }
    for (int i = 2 * OFFSET; i >= 0; i--) {
      k -= count[i];
      if (k <= 0) {
        return i - OFFSET;
      }
    }
    return 0;  // never reached for valid input
  }

  // Method 5: Quickselect with a random pivot.
  // Split the current range into: bigger | equal | smaller than the pivot,
  // then continue only in the part that holds index k - 1.
  // Grouping equal values keeps arrays full of duplicates fast.
  int byQuickSelect(vector<int>& nums, int k) {
    int target = k - 1;  // index of the answer in descending order
    int low = 0, high = (int)nums.size() - 1;

    while (low <= high) {
      int pivot = nums[low + rand() % (high - low + 1)];
      int bigger = low;    // next slot for a value > pivot
      int i = low;         // value being examined
      int smaller = high;  // next slot for a value < pivot

      while (i <= smaller) {
        if (nums[i] > pivot) {
          swap(nums[i++], nums[bigger++]);
        } else if (nums[i] < pivot) {
          swap(nums[i], nums[smaller--]);  // recheck nums[i]
        } else {
          i++;
        }
      }

      if (target < bigger) {
        high = bigger - 1;
      } else if (target > smaller) {
        low = smaller + 1;
      } else {
        return pivot;
      }
    }
    return 0;  // never reached for valid input
  }

  // The function LeetCode calls.
  int findKthLargest(vector<int>& nums, int k) { return byMinHeap(nums, k); }
};

// Test harness: runs every method on a fresh copy of each input.
int main() {
  struct Test {
    vector<int> nums;
    int k;
    int expected;
  };

  vector<Test> tests = {
      {{3, 2, 1, 5, 6, 4}, 2, 5},
      {{3, 2, 3, 1, 2, 4, 5, 5, 6}, 4, 4},
      {{1}, 1, 1},
      {{-1, -1, -3}, 3, -3},
      {{10000, -10000, 0}, 1, 10000},
  };

  using Method = int (Solution::*)(vector<int>&, int);
  vector<pair<const char*, Method>> methods = {
      {"Sorting", &Solution::bySorting},
      {"Max-heap", &Solution::byMaxHeap},
      {"Min-heap", &Solution::byMinHeap},
      {"Counting", &Solution::byCounting},
      {"Quickselect", &Solution::byQuickSelect},
  };

  Solution solution;
  bool allPassed = true;

  for (auto& method : methods) {
    int passed = 0;
    for (auto& test : tests) {
      vector<int> copy = test.nums;  // some methods reorder the array
      if ((solution.*method.second)(copy, test.k) == test.expected) {
        passed++;
      }
    }
    cout << method.first << ": " << passed << "/" << tests.size()
         << " passed\n";
    allPassed = allPassed && passed == (int)tests.size();
  }

  return allPassed ? 0 : 1;
}