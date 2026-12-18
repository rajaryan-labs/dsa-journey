
/*
 * ============================================================================
 * LeetCode 215 - Kth Largest Element in an Array
 * ============================================================================
 *
 * Difficulty : Medium
 * Topics     : Array, Sorting, Heap, Counting, Quickselect
 * Problem    : https://leetcode.com/problems/kth-largest-element-in-an-array/
 *
 * PROBLEM STATEMENT
 * ----------------------------------------------------------------------------
 * Given an integer array nums and an integer k, return the kth largest
 * element in the array.
 *
 * The kth largest element is determined by its position in descending
 * sorted order, NOT by its position among distinct elements.
 *
 * Example:
 *   nums = {5, 3, 5, 2, 1}, k = 2
 *
 *   Descending order: {5, 5, 3, 2, 1}
 *   Answer: 5
 *
 * Duplicate elements are counted individually.
 *
 * CONSTRAINTS
 * ----------------------------------------------------------------------------
 *   1 <= k <= nums.size() <= 100000
 *   -10000 <= nums[i] <= 10000
 *
 * FOLLOW-UP
 * ----------------------------------------------------------------------------
 * Can you solve the problem without sorting the entire array?
 *
 * APPROACHES AND COMPLEXITIES
 * ----------------------------------------------------------------------------
 *
 * Let:
 *   n = number of elements in nums
 *   k = requested rank
 *   R = range of possible values (20001 for this problem)
 *
 *   Approach           Time Complexity        Auxiliary Space
 *   -----------------  ---------------------  ----------------
 *   1. Sorting         O(n log n)             O(log n)*
 *   2. Max-Heap        O(n + k log n)         O(n)
 *   3. Min-Heap        O(n log(k + 1))        O(k)
 *   4. Counting        O(n + R)               O(R)
 *   5. Quickselect     O(n) expected          O(1)
 *                      O(n^2) worst case
 *
 *   * Sorting space assumes a typical std::sort implementation.
 *
 * ============================================================================
 */

#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <random>
#include <utility>
#include <vector>

using namespace std;

class Solution {
 public:

  // ==========================================================================
  // METHOD 1: SORTING
  // ==========================================================================
  /*
   * INTUITION:
   *
   * If we arrange all elements in descending order, the kth largest
   * element will be directly available at index k - 1.
   *
   * Example:
   *   nums = {3, 2, 1, 5, 6, 4}, k = 2
   *
   *   Sorted: {6, 5, 4, 3, 2, 1}
   *   Index:    0  1  2  3  4  5
   *
   *   Answer = nums[k - 1] = nums[1] = 5
   *
   * Time Complexity : O(n log n)
   * Auxiliary Space : O(log n) for typical std::sort implementations
   *
   * Note:
   *   This method modifies the original array.
   */

  int bySorting(vector<int>& nums, int k) {
    // Reverse iterators allow us to sort in descending order.
    sort(nums.rbegin(), nums.rend());

    // Convert the 1-based rank into a 0-based array index.
    return nums[k - 1];
  }


  // ==========================================================================
  // METHOD 2: MAX-HEAP
  // ==========================================================================
  /*
   * INTUITION:
   *
   * A max-heap always keeps the largest available element at its top.
   *
   * If we remove the largest element k - 1 times, the next largest
   * element will be the kth largest element.
   *
   * Example:
   *   nums = {3, 2, 1, 5, 6, 4}, k = 3
   *
   *   Remove 6 -> 1st largest
   *   Remove 5 -> 2nd largest
   *   Top is 4 -> 3rd largest (answer)
   *
   * WHY THIS WORKS:
   *
   * After removing the first k - 1 largest elements, the heap contains
   * every remaining element, and its top is the largest among them.
   *
   * Time Complexity : O(n + k log n)
   * Auxiliary Space : O(n)
   *
   * Note:
   *   The original array remains unchanged.
   */

  int byMaxHeap(vector<int>& nums, int k) {
    // Construct a max-heap from all elements using heapification.
    // Building the heap this way takes O(n) time.
    priority_queue<int> maxHeap(nums.begin(), nums.end());

    // Remove the first k - 1 largest elements.
    for (int rank = 1; rank < k; rank++) {
      maxHeap.pop();
    }

    // The largest remaining element is the kth largest.
    return maxHeap.top();
  }


  // ==========================================================================
  // METHOD 3: MIN-HEAP (SIZE K)
  // ==========================================================================
  /*
   * INTUITION:
   *
   * We do not need to store all n elements to find the kth largest.
   * We only need to maintain the k largest elements encountered so far.
   *
   * A min-heap allows us to efficiently remove the smallest element
   * whenever we have more than k candidates.
   *
   * Example:
   *   nums = {3, 2, 1, 5, 6, 4}, k = 3
   *
   *   Process 3 -> {3}
   *   Process 2 -> {2, 3}
   *   Process 1 -> {1, 2, 3}
   *   Process 5 -> {2, 3, 5}  (remove 1)
   *   Process 6 -> {3, 5, 6}  (remove 2)
   *   Process 4 -> {4, 5, 6}  (remove 3)
   *
   *   The heap contains the three largest elements: 4, 5, 6.
   *   The smallest among them is 4, which is the third largest overall.
   *
   *   Note: The examples show heap contents, not internal heap layout.
   *
   * WHY A MIN-HEAP INSTEAD OF A MAX-HEAP?
   *
   * Among the k largest candidates, we want to discard the smallest
   * whenever a better candidate arrives.
   *
   * A min-heap gives direct access to that smallest candidate.
   *
   * Time Complexity : O(n log(k + 1))
   * Auxiliary Space : O(k)
   *
   * Note:
   *   The original array remains unchanged.
   */

  int byMinHeap(vector<int>& nums, int k) {
    // greater<int> changes the default max-heap into a min-heap.
    priority_queue<int, vector<int>, greater<int>> minHeap;

    for (int num : nums) {

      // Until we have k candidates, every element is useful.
      if (static_cast<int>(minHeap.size()) < k) {
        minHeap.push(num);
      }

      // Once the heap is full, a new element is useful only if it
      // is larger than the smallest existing candidate.
      else if (num > minHeap.top()) {
        minHeap.pop();
        minHeap.push(num);
      }

      // Otherwise, ignore num because we already have k elements
      // that are greater than or equal to it.
    }

    // The smallest among the k largest elements is the kth largest.
    return minHeap.top();
  }


  // ==========================================================================
  // METHOD 4: FREQUENCY COUNTING
  // ==========================================================================
  /*
   * INTUITION:
   *
   * Sorting is unnecessary if we already know how many times each
   * possible integer occurs in the array.
   *
   * We create a frequency array where:
   *
   *   Index        -> represents a particular integer
   *   Stored value -> represents its number of occurrences
   *
   * THE PROBLEM WITH NEGATIVE NUMBERS:
   *
   * Normally, we could store frequencies using:
   *
   *   frequency[num]++;
   *
   * However, nums can contain negative integers, and negative array
   * indices are invalid in C++.
   *
   * THE SOLUTION: OFFSET
   *
   * An offset is simply a constant added to a number to translate
   * it into a valid array index.
   *
   *   Index          = Original Number + OFFSET
   *   Original Number = Index - OFFSET
   *
   * Since the smallest possible number is -10000,
   * choosing OFFSET = 10000 makes every index non-negative.
   *
   *   Original Value      Calculation          Index
   *   ---------------     ----------------     -----
   *   -10000              -10000 + 10000       0
   *   -1                      -1 + 10000       9999
   *    0                       0 + 10000       10000
   *    1                       1 + 10000       10001
   *    10000               10000 + 10000       20000
   *
   * The largest possible index is 20000.
   * Therefore, we need 20001 frequency positions.
   *
   * IMPORTANT:
   *
   * Adding the same offset to every number preserves their relative
   * ordering. Larger numbers still correspond to larger indices.
   *
   * FINDING THE KTH LARGEST:
   *
   * Traverse the frequency array from right to left, because larger
   * indices represent larger original numbers.
   *
   * Instead of processing individual occurrences, subtract the
   * entire frequency of each number from k.
   *
   * Example:
   *   nums = {3, -2, 4, 1, 4, 3, -1}, k = 4
   *
   *   Descending order: {4, 4, 3, 3, 1, -1, -2}
   *
   *   Number    Frequency    Remaining k
   *   ------    ---------    -----------
   *      4          2         4 - 2 = 2
   *      3          2         2 - 2 = 0
   *
   *   Answer = 3
   *
   * WHY CHECK k <= 0 INSTEAD OF k == 0?
   *
   * Multiple occurrences of the same number may cause k to skip zero.
   *
   * Example:
   *   nums = {5, 5, 5, 5, 3}, k = 2
   *
   *   Frequency of 5 = 4
   *   Remaining k    = 2 - 4 = -2
   *
   *   The second largest element is still 5.
   *
   * Time Complexity : O(n + R)
   * Auxiliary Space : O(R)
   *
   * Note:
   *   This approach is efficient when the range of possible integer
   *   values is relatively small.
   *
   *   The original array remains unchanged.
   */

  int byCounting(vector<int>& nums, int k) {
    // Value boundaries provided by the problem constraints.
    const int MIN_VALUE = -10000;
    const int MAX_VALUE = 10000;

    // Shift the smallest possible value to index 0.
    const int OFFSET = -MIN_VALUE;

    // Number of possible integer values, including both boundaries.
    const int RANGE = MAX_VALUE - MIN_VALUE + 1;

    // Initially, every possible number has zero occurrences.
    vector<int> frequency(RANGE, 0);

    // ------------------------------------------------------------------------
    // Step 1: Count the occurrences of every number.
    // ------------------------------------------------------------------------
    for (int num : nums) {
      // Translate the original number into a valid array index.
      int index = num + OFFSET;

      // Record one more occurrence of this number.
      frequency[index]++;
    }

    // ------------------------------------------------------------------------
    // Step 2: Traverse from the largest possible value to the smallest.
    // ------------------------------------------------------------------------
    for (int index = RANGE - 1; index >= 0; index--) {

      // Consume all occurrences of the current number at once.
      k -= frequency[index];

      // If the requested rank falls within the current group,
      // this number must be the kth largest.
      if (k <= 0) {

        // Reverse the offset to recover the original number.
        return index - OFFSET;
      }
    }

    // Unreachable when the input satisfies the problem constraints.
    return 0;
  }


  // ==========================================================================
  // METHOD 5: RANDOMIZED QUICKSELECT (THREE-WAY PARTITIONING)
  // ==========================================================================
  /*
   * INTUITION:
   *
   * Quickselect is based on the partitioning idea used in Quicksort.
   *
   * However, Quicksort recursively sorts both partitions, whereas
   * Quickselect only explores the partition containing the answer.
   *
   * We do not need to sort the entire array to find one particular rank.
   *
   * THREE-WAY PARTITIONING:
   *
   * Choose a random element as the pivot and rearrange the current
   * search range into three groups:
   *
   *   [ Greater than pivot | Equal to pivot | Smaller than pivot ]
   *
   * Example:
   *   nums = {3, 2, 5, 1, 3, 6, 3}
   *   pivot = 3
   *
   *   After partitioning, one possible arrangement is:
   *
   *       {5, 6, 3, 3, 3, 1, 2}
   *        ----- ------- -----
   *           >      =      <
   *
   * The groups appear in descending order relative to the pivot,
   * but individual elements inside each group need not be sorted.
   *
   * DECIDING WHICH PARTITION TO SEARCH:
   *
   * The kth largest element belongs at index k - 1 in descending order.
   *
   *   Target lies in greater group -> Search left partition
   *   Target lies in equal group   -> Return pivot
   *   Target lies in smaller group -> Search right partition
   *
   * WHY THREE-WAY PARTITIONING?
   *
   * It groups duplicate values together, allowing Quickselect to
   * eliminate all occurrences of the pivot in a single iteration.
   *
   * This is especially useful for arrays containing many duplicates.
   *
   * WHY RANDOMIZE THE PIVOT?
   *
   * Randomization reduces the likelihood of repeatedly choosing poor
   * pivots that create highly unbalanced partitions.
   *
   * It provides expected linear time, but does not completely
   * eliminate the quadratic worst case.
   *
   * Time Complexity : O(n) expected
   *                   O(n^2) worst case
   *
   * Auxiliary Space : O(1)
   *
   * Note:
   *   This implementation is iterative, so there is no recursive
   *   call stack. It modifies the original array.
   */

  int byQuickSelect(vector<int>& nums, int k) {
    // Random number generator, initialized once.
    static mt19937 generator(random_device{}());

    // Desired index if the array were sorted in descending order.
    const int target = k - 1;

    // Boundaries of the current search range.
    int low = 0;
    int high = static_cast<int>(nums.size()) - 1;

    while (low <= high) {

      // ----------------------------------------------------------------------
      // Step 1: Choose a uniformly random pivot from the current range.
      // ----------------------------------------------------------------------
      uniform_int_distribution<int> distribution(low, high);

      int pivot = nums[distribution(generator)];

      // ----------------------------------------------------------------------
      // Step 2: Partition the current range into three groups.
      // ----------------------------------------------------------------------

      int greaterEnd = low;
      int current = low;
      int smallerStart = high;

      /*
       * During partitioning, the array maintains four regions:
       *
       *   [low, greaterEnd - 1]      -> Greater than pivot
       *   [greaterEnd, current - 1]  -> Equal to pivot
       *   [current, smallerStart]    -> Not yet examined
       *   [smallerStart + 1, high]    -> Smaller than pivot
       *
       * Continue until no unexamined elements remain.
       */

      while (current <= smallerStart) {

        if (nums[current] > pivot) {

          // Move the larger element into the greater-than region.
          swap(nums[current], nums[greaterEnd]);

          greaterEnd++;
          current++;
        }

        else if (nums[current] < pivot) {

          // Move the smaller element into the smaller-than region.
          swap(nums[current], nums[smallerStart]);

          smallerStart--;

          // Do NOT increment current.
          //
          // The element brought from the right has not yet been
          // examined and must be processed in the next iteration.
        }

        else {

          // The current element already belongs to the equal region.
          current++;
        }
      }

      // At this point:
      //
      //   [low, greaterEnd - 1]       -> Greater than pivot
      //   [greaterEnd, smallerStart]  -> Equal to pivot
      //   [smallerStart + 1, high]    -> Smaller than pivot

      // ----------------------------------------------------------------------
      // Step 3: Continue only in the partition containing the target.
      // ----------------------------------------------------------------------

      if (target < greaterEnd) {

        // The target belongs to the greater-than-pivot region.
        high = greaterEnd - 1;
      }

      else if (target > smallerStart) {

        // The target belongs to the smaller-than-pivot region.
        low = smallerStart + 1;
      }

      else {

        // The target belongs to the equal-to-pivot region.
        // Every element in this region has the same value.
        return pivot;
      }
    }

    // Unreachable when the input satisfies the problem constraints.
    return 0;
  }


  // ==========================================================================
  // LEETCODE ENTRY POINT
  // ==========================================================================
  /*
   * LeetCode calls this function to evaluate the submission.
   *
   * Frequency Counting is selected because the problem guarantees
   * a small, fixed range of possible integer values.
   *
   * To experiment with another approach, simply change the method
   * called below.
   */

  int findKthLargest(vector<int>& nums, int k) {
    return byCounting(nums, k);
  }
};


// ============================================================================
// LOCAL TEST HARNESS
// ============================================================================
/*
 * This section is only for local testing and experimentation.
 *
 * It runs every approach against the same collection of test cases
 * and verifies that each method produces the expected answer.
 *
 * For LeetCode submission, remove the main() function.
 */

int main() {
  struct TestCase {
    vector<int> nums;
    int k;
    int expected;
  };

  vector<TestCase> tests = {

      // Standard example.
      {{3, 2, 1, 5, 6, 4}, 2, 5},

      // Array containing duplicate elements.
      {{3, 2, 3, 1, 2, 4, 5, 5, 6}, 4, 4},

      // Single-element array.
      {{1}, 1, 1},

      // Negative numbers.
      {{-1, -1, -3}, 3, -3},

      // Minimum and maximum allowed values.
      {{10000, -10000, 0}, 1, 10000},
      {{10000, -10000, 0}, 3, -10000},

      // All elements are identical.
      {{5, 5, 5, 5, 5}, 3, 5},

      // Duplicate frequencies can make k skip zero.
      {{5, 5, 5, 5, 3, 2}, 2, 5},

      // Already sorted in ascending order.
      {{1, 2, 3, 4, 5}, 2, 4},

      // Already sorted in descending order.
      {{5, 4, 3, 2, 1}, 4, 2},

      // Mixed positive, negative and zero values.
      {{-3, 0, 2, -1, 2, 0}, 4, 0},

      // k equals the array size: find the smallest element.
      {{8, 3, 6, 1, 9}, 5, 1},
  };

  /*
   * A pointer to a member function allows us to store different
   * Solution methods and invoke them through a common interface.
   */

  using Method = int (Solution::*)(vector<int>&, int);

  vector<pair<const char*, Method>> methods = {
      {"Sorting",      &Solution::bySorting},
      {"Max-Heap",     &Solution::byMaxHeap},
      {"Min-Heap",     &Solution::byMinHeap},
      {"Counting",     &Solution::byCounting},
      {"Quickselect",  &Solution::byQuickSelect},
  };

  Solution solution;
  bool allPassed = true;

  cout << "========================================\n";
  cout << "LeetCode 215 - Test Results\n";
  cout << "========================================\n\n";

  for (const auto& method : methods) {

    int passed = 0;

    for (const auto& test : tests) {

      // Sorting and Quickselect modify the input array.
      // Give every method an independent copy to ensure fair testing.
      vector<int> input = test.nums;

      // Invoke the selected member function.
      int actual = (solution.*method.second)(input, test.k);

      if (actual == test.expected) {
        passed++;
      }

      else {
        allPassed = false;

        cout << "[FAILED] " << method.first << "\n";
        cout << "  k        : " << test.k << "\n";
        cout << "  Expected : " << test.expected << "\n";
        cout << "  Actual   : " << actual << "\n\n";
      }
    }

    cout << method.first << ": "
         << passed << "/" << tests.size()
         << " tests passed\n";
  }

  cout << "\n========================================\n";

  if (allPassed) {
    cout << "All methods passed all test cases.\n";
  } else {
    cout << "One or more test cases failed.\n";
  }

  cout << "========================================\n";

  // Return 0 on success and 1 if any test failed.
  return allPassed ? 0 : 1;
}
