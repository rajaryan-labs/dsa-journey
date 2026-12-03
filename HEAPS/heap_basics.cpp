#include <algorithm>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>

using namespace std;

// ============================================================================
// PART 1: IMPLEMENTATIONS
// ============================================================================

// 1A. Custom Min-Heap (from scratch using a dynamic array)
// Rule: Every parent node is smaller than or equal to its children.
class MinHeap {
 private:
  vector<int> heap;

  int parent(int i) { return (i - 1) / 2; }
  int leftChild(int i) { return 2 * i + 1; }
  int rightChild(int i) { return 2 * i + 2; }

  // Move a newly added element UP until the heap rule is restored
  void siftUp(int index) {
    while (index > 0 && heap[parent(index)] > heap[index]) {
      swap(heap[parent(index)], heap[index]);
      index = parent(index);
    }
  }

  // Move the root element DOWN until the heap rule is restored
  void siftDown(int index) {
    int size = (int)heap.size();
    while (leftChild(index) < size) {
      int smallest = index;
      int left = leftChild(index);
      int right = rightChild(index);

      if (left < size && heap[left] < heap[smallest]) {
        smallest = left;
      }
      if (right < size && heap[right] < heap[smallest]) {
        smallest = right;
      }
      if (smallest == index) {
        break;  // Already in the right spot
      }

      swap(heap[index], heap[smallest]);
      index = smallest;
    }
  }

 public:
  void push(int value) {
    heap.push_back(value);
    siftUp((int)heap.size() - 1);
  }

  void pop() {
    if (heap.empty()) return;
    heap[0] = heap.back();  // Move last element to root
    heap.pop_back();
    if (!heap.empty()) {
      siftDown(0);
    }
  }

  int top() const { return heap[0]; }
  bool empty() const { return heap.empty(); }
  int size() const { return (int)heap.size(); }

  // Convert an unsorted array into a valid Min-Heap in O(n) time
  void buildHeap(const vector<int>& arr) {
    heap = arr;
    // Start from the last non-leaf node and sift down
    for (int i = (int)(heap.size() / 2) - 1; i >= 0; i--) {
      siftDown(i);
    }
  }
};

// 1B. C++ Built-in Heaps (STL priority_queue)
void stlHeapQuickReference() {
  // Max-Heap is the default in C++ (largest element stays on top)
  priority_queue<int> maxHeap;

  // Min-Heap requires two extra template arguments (smallest element stays on
  // top)
  priority_queue<int, vector<int>, greater<int>> minHeap;
}

// ============================================================================
// PART 2: PRACTICAL EXAMPLES (Easy -> Advanced)
// ============================================================================

// Example 1: Kth Largest Element (LeetCode 215)
// Idea: Keep a Min-Heap of size k. Drop anything smaller than the top k
// elements.
int findKthLargest(const vector<int>& nums, int k) {
  priority_queue<int, vector<int>, greater<int>> minHeap;

  for (int num : nums) {
    minHeap.push(num);
    if ((int)minHeap.size() > k) {
      minHeap.pop();  // Remove the smallest so only top k remain
    }
  }
  return minHeap.top();
}

// Example 2: Top K Frequent Elements (LeetCode 347)
// Idea: Count frequencies, then use a Min-Heap of pairs {frequency, number}.
vector<int> topKFrequent(const vector<int>& nums, int k) {
  unordered_map<int, int> freqMap;
  for (int num : nums) {
    freqMap[num]++;
  }

  // Pairs are compared by their first value (frequency) automatically
  priority_queue<pair<int, int>, vector<pair<int, int>>,
                 greater<pair<int, int>>>
      minHeap;

  for (const auto& entry : freqMap) {
    int num = entry.first;
    int count = entry.second;
    minHeap.push(make_pair(count, num));
    if ((int)minHeap.size() > k) {
      minHeap.pop();
    }
  }

  vector<int> result;
  while (!minHeap.empty()) {
    result.push_back(minHeap.top().second);
    minHeap.pop();
  }
  return result;
}

// Example 3: Merge K Sorted Linked Lists (LeetCode 23)
// Idea: Put the head of each list into a Min-Heap to always grab the next
// smallest node.
struct ListNode {
  int val;
  ListNode* next;
  ListNode(int v) : val(v), next(nullptr) {}
};

ListNode* mergeKLists(const vector<ListNode*>& lists) {
  using NodeEntry = pair<int, ListNode*>;
  priority_queue<NodeEntry, vector<NodeEntry>, greater<NodeEntry>> minHeap;

  for (ListNode* head : lists) {
    if (head != nullptr) {
      minHeap.push({head->val, head});
    }
  }

  ListNode dummy(0);
  ListNode* tail = &dummy;

  while (!minHeap.empty()) {
    ListNode* smallestNode = minHeap.top().second;
    minHeap.pop();

    tail->next = smallestNode;
    tail = tail->next;

    if (smallestNode->next != nullptr) {
      minHeap.push({smallestNode->next->val, smallestNode->next});
    }
  }
  return dummy.next;
}

// Example 4: Median from a Data Stream (LeetCode 295)
// Idea: Split numbers into two halves:
//       - lowerHalf (Max-Heap): stores the smaller half of numbers
//       - upperHalf (Min-Heap): stores the larger half of numbers
class MedianFinder {
 private:
  priority_queue<int> lowerHalf;
  priority_queue<int, vector<int>, greater<int>> upperHalf;

 public:
  void addNum(int num) {
    lowerHalf.push(num);

    // Ensure every number in lowerHalf <= every number in upperHalf
    upperHalf.push(lowerHalf.top());
    lowerHalf.pop();

    // Keep lowerHalf equal in size or 1 element larger than upperHalf
    if (upperHalf.size() > lowerHalf.size()) {
      lowerHalf.push(upperHalf.top());
      upperHalf.pop();
    }
  }

  double findMedian() {
    if (lowerHalf.size() > upperHalf.size()) {
      return lowerHalf.top();
    }
    return (lowerHalf.top() + upperHalf.top()) / 2.0;
  }
};

// Example 5: Task Scheduler (LeetCode 621)
// Idea: Always schedule the most frequent remaining tasks first in blocks of (n
// + 1).
int leastInterval(const vector<char>& tasks, int n) {
  vector<int> counts(26, 0);
  for (char task : tasks) {
    counts[task - 'A']++;
  }

  priority_queue<int> maxHeap;
  for (int count : counts) {
    if (count > 0) {
      maxHeap.push(count);
    }
  }

  int totalTime = 0;
  while (!maxHeap.empty()) {
    vector<int> remaining;
    int cycleLength = n + 1;

    while (cycleLength > 0 && !maxHeap.empty()) {
      int currentCount = maxHeap.top();
      maxHeap.pop();
      if (currentCount - 1 > 0) {
        remaining.push_back(currentCount - 1);
      }
      cycleLength--;
    }

    for (int count : remaining) {
      maxHeap.push(count);
    }

    // If tasks remain, we used the full (n + 1) window (including idle slots).
    // If no tasks remain, only add the slots actually executed in this final
    // round.
    totalTime += maxHeap.empty() ? (n + 1 - cycleLength) : (n + 1);
  }
  return totalTime;
}

// ============================================================================
// PART 3: RUNNABLE EXAMPLES
// ============================================================================

ListNode* buildLinkedList(const vector<int>& values) {
  ListNode dummy(0);
  ListNode* tail = &dummy;
  for (int val : values) {
    tail->next = new ListNode(val);
    tail = tail->next;
  }
  return dummy.next;
}

int main() {
  // --- Implementation Demo ---
  cout << "1. Custom Min-Heap:\n";
  MinHeap minHeap;
  for (int x : {5, 3, 8, 1, 4, 9, 2}) {
    minHeap.push(x);
  }
  cout << "   Sorted pop order: ";
  while (!minHeap.empty()) {
    cout << minHeap.top() << " ";
    minHeap.pop();
  }
  cout << "\n";

  minHeap.buildHeap({4, 10, 3, 5, 1});
  cout << "   Top after O(n) buildHeap: " << minHeap.top() << "\n\n";

  // --- Example 1: Kth Largest ---
  vector<int> nums = {3, 2, 1, 5, 6, 4};
  cout << "2. 2nd Largest in {3, 2, 1, 5, 6, 4}: " << findKthLargest(nums, 2)
       << "\n\n";

  // --- Example 2: Top K Frequent ---
  vector<int> freqNums = {1, 1, 1, 2, 2, 3};
  cout << "3. Top 2 Frequent in {1, 1, 1, 2, 2, 3}: ";
  for (int x : topKFrequent(freqNums, 2)) {
    cout << x << " ";
  }
  cout << "\n\n";

  // --- Example 3: Merge K Sorted Lists ---
  vector<ListNode*> lists = {buildLinkedList({1, 4, 5}),
                             buildLinkedList({1, 3, 4}),
                             buildLinkedList({2, 6})};
  cout << "4. Merged K Sorted Lists: ";
  ListNode* merged = mergeKLists(lists);
  while (merged != nullptr) {
    cout << merged->val << " ";
    merged = merged->next;
  }
  cout << "\n\n";

  // --- Example 4: Median Stream ---
  cout << "5. Running Median for {1, 2, 3, 4, 5}:\n";
  MedianFinder medianFinder;
  for (int x : {1, 2, 3, 4, 5}) {
    medianFinder.addNum(x);
    cout << "   Added " << x << " -> Median: " << medianFinder.findMedian()
         << "\n";
  }
  cout << "\n";

  // --- Example 5: Task Scheduler ---
  vector<char> tasks = {'A', 'A', 'A', 'B', 'B', 'B'};
  cout << "6. Task Scheduler (cooldown = 2): " << leastInterval(tasks, 2)
       << " intervals\n";

  return 0;
}
