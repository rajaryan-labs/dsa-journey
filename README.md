# DSA Journey

This repository contains my personal journey learning Data Structures and Algorithms (DSA). It includes implementations, exercises, and practice problems in C++.

## Start with one trace

Open the [binary search demo](BINARY-SEARCH/binary_search_basic.cpp). Its first array is `[-1, 0, 3, 4, 5, 9, 12]`. Find `9` on paper. Write down the two endpoints and the middle value at each step. What property of the input lets you discard half the array?

From the repository root, run the demo in PowerShell with G++ installed.

```powershell
g++ -std=c++14 BINARY-SEARCH/binary_search_basic.cpp -o dsa-lesson.exe
.\dsa-lesson.exe
```

<details>
<summary>Check your trace</summary>

The first interval is indices `[0, 6]`. The middle value is `4`. Since the array is sorted, every value through index 3 is too small. The next interval is `[4, 6]`, and its middle value is `9` at index `5`. The program prints `5`, then `1` for its second example. Try searching for `8` and trace when the interval becomes empty.

</details>

## Study path

Work down the table on a first pass. For revision, attempt the task in the right column before opening the lesson.

| Concept | Lesson | Try from memory |
| --- | --- | --- |
| Search and ordering | [Array searching](ARRAYS/04_Searching.cpp) | Find the first and last `2` in `[1, 2, 2, 2, 5]`. Which boundary moves after each match? |
| Two pointers | [Two Sum II](TWO-POINTERS/two_pointer_patterns.cpp) | On sorted `[2, 7, 11, 15]`, trace target `18`. Which index can you discard when the sum is too small? |
| Contiguous ranges | [Subarray sums with a window](ARRAYS/08_Classic_Problems.cpp) · [Prefix sums](ARRAYS/09_Prefix_Sums.cpp) | On `[4, -1]`, target `3`, what happens if you shrink the window as soon as its sum is too large? |
| Linked lists | [Swap adjacent nodes](LINKED-LIST/exercises/swapPairs.cpp) | Draw the links for `1 → 2 → 3` before and after swapping the first pair. Which pointer keeps the third node reachable? |
| Stacks and queues | [Stock span](STACK/StockSpan.cpp) · [Sliding window maximum](QUEUE/FIFO/sliding_window_maximum.cpp) | Draw the deque of candidate indices for `[3, 1, 2]` with window size 2. Which index expires, and which becomes redundant? |
| Recursion and backtracking | [Subsets](RECURSION/subsets.cpp) | Draw the include/exclude tree for `[1, 2]`. At which point do you undo each choice? |
| Trees | [Binary tree traversals](BINARY-TREE/BinaryTree_Basics.cpp) | Sketch a root with two leaf children. Where does the root appear in preorder, inorder and postorder? |
| Graph traversal and paths | [BFS](GRAPHS/02_BFS_Traversal.cpp) · [Bellman–Ford](GRAPHS/10_BellmanFord.cpp) | When does the path with the fewest edges also have the lowest cost? What happens to a destination you can reach after looping around a negative cycle? |
| Dynamic programming | [0/1 and unbounded knapsack](DYNAMIC-PROGRAMMING/2-D/dp_knapsack_0_1.cpp) | Give one item weight 2 and value 3. With capacity 4, trace a single row of DP in each direction. |

## Mixed revision

Try each question with the topic folders closed. Say which algorithm you would use, why its next step is valid, and how much time and extra space it needs.

<details>
<summary>1. How many non-empty contiguous ranges in [1, -1, 1] sum to 1?</summary>

Three ranges qualify. Each `1` on its own counts, and so does the whole array. The running prefix totals including the empty prefix are `[0, 1, 0, 1]`. At each endpoint, count earlier totals equal to the current total minus 1. The final endpoint matches two earlier zeroes. A frequency map gives O(n) expected time and O(n) extra space.

</details>

<details>
<summary>2. In stock span, what should three equal prices [5, 5, 5] return?</summary>

The spans are `[1, 2, 3]`. Today's span includes preceding equal prices. Pop indices whose prices are less than or equal to today's, leaving the nearest strictly higher price as the boundary. Each index is pushed once and popped at most once, so computing all spans takes O(n) time and O(n) extra space.

</details>

<details>
<summary>3. With one item of weight 2 and value 3, why can a knapsack of capacity 4 give either 3 or 6?</summary>

For a single copy, scan capacities downward. At capacity 4, `dp[2]` still represents the previous row, so taking the item gives 3. When copies are unlimited, scan upward. At capacity 4, `dp[2]` already includes one copy, so another gives 6. For n item types and capacity W, both versions take O(nW) time and O(W) extra space.

</details>

## Progress Tracker

Open the [prep tracker](dsa-prep-tracker.html) locally in your browser and log a problem you solved. It comes up for review the next day. Under **Due for review**, try it again from a blank file and test an edge case. **Needed a hint** schedules another attempt tomorrow. **Solved from memory** spaces the next reviews 3, 7 and then 14 days apart. The tracker saves progress in the same browser.

## Topic folders

- [**ARRAYS**](ARRAYS/) covers basics, insertion, deletion, searching, sorting, rotation, 2D arrays, classic problems and prefix sums.
- [**BACKTRACKING**](BACKTRACKING/) — Subsets I/II, Permutations I/II, Combination Sum I/II, Word Search, Palindrome Partitioning, Letter Combinations.
- [**BASICS**](BASICS/) — Data Type Modifiers (`signed`, `unsigned`, `short`, `long`), Variable Scope & Shadowing, Type Casting (`static_cast`, etc.), and Lambda Functions.
- [**BINARY-SEARCH**](BINARY-SEARCH/) — Iterative, Recursive, Binary Search on Answer Space, Rotated Sorted Array, Peak Element.
- [**BINARY-SEARCH-TREE**](BINARY-SEARCH-TREE/) — Insert, Search, Delete, Inorder Predecessor/Successor, Merge Two BSTs, Advanced BST (Floor/Ceil, Kth Element, LCA, Validate).
- [**BINARY-TREE**](BINARY-TREE/) — Traversals, Height, Count, Sum, Top/Bottom Views, Paths, LCA, Construction, Flatten, Morris Traversal.
- [**BIT-MANIPULATION**](BIT-MANIPULATION/) — Complete reference on &, |, ^, ~, <<, >>, advanced bitwise tricks, and **operator precedence**.
- [**DYNAMIC-PROGRAMMING**](DYNAMIC-PROGRAMMING/)
  - _1-D_: Fibonacci, Coin Change, House Robber, Maximize Cuts, Min Cost Tickets, Derangement of Balls, Longest Increasing Subsequence (LIS).
  - _2-D_: Longest Common Subsequence (LCS) & Variants, 0/1 Knapsack & Variants, Edit Distance & String DP.
  - _Root_: Maximal Rectangle.
- [**GRAPHS**](GRAPHS/) — Graph Basics, BFS/DFS, Cycle Detection, Topological Sort, Dijkstra, Bellman-Ford, Prim's, Kruskal's MST (DSU), Floyd-Warshall, Bridges & Articulation Points, Strongly Connected Components (Kosaraju & Tarjan).
- [**GREEDY**](GREEDY/) — Activity Selection, Fractional Knapsack, Job Scheduling, Huffman Encoding, Jump Game, Gas Station, Candy, Merge Intervals.
- [**HEAPS**](HEAPS/) — Custom Min-Heap, Kth Largest, Top K Frequent, Merge K Sorted Lists, Median from Data Stream, Task Scheduler.
- [**CHALLENGES**](CHALLENGES) contains worked problems grouped by topic, including [Container With Most Water](CHALLENGES/ARRAYS/11_Container_With_Most_Water.cpp) and [Allocate Books](CHALLENGES/BINARY-SEARCH/allocate_books_binary_search.cpp).
- [**LINKED-LIST**](LINKED-LIST/) — Singly, Doubly, and Circular linked list implementations and exercises.
- [**MATHS**](MATHS/) — Prime Check, Prime Count, Armstrong Number, Number Conversion.
- [**OOPs**](OOPs/) — Encapsulation, Inheritance, Polymorphism, Abstraction.
- [**POINTERS**](POINTERS/) — Array vs Pointer, Double Pointers, Pointer Arithmetic.
- [**QUEUE**](QUEUE/) — FIFO, Circular Queue, Deque.
- [**RECURSION**](RECURSION/) — Basics Demo, Is Sorted, Merge Sort, Quick Sort, Count Inversions, Subsets, Unique Subsets, Combination Sum, Palindrome Partition, N-Queens, Rat in a Maze, Sudoku Solver, Knight Tour.
- [**SEGMENT-TREE**](SEGMENT-TREE/) — Range Sum Query, Range Min Query, Lazy Propagation, Fenwick Tree (BIT).
- [**SLIDING-WINDOW**](SLIDING-WINDOW/) — Fixed and Variable Window, Minimum Window Substring, Permutation in String, Sliding Window Maximum.
- [**SORTING**](SORTING/) — Bubble, Selection, Insertion, Merge, Quick, Heap, Counting, Radix, Shell Sort.
- [**STACK**](STACK/) — Stack using Vector, Stack using Linked List, STL Stack; Problems: Valid Parentheses, Next Greater Element (I, II), Previous/Next Element, Stock Span, Largest Rectangle in Histogram, Baseball Score, Trapping Rain Water (LC 42), Celebrity Problem, Remove Adjacent Duplicates, Min Stack.
- [**STL_C++**](STL_C++/) — Vector, List, Deque, Pair, Stack, Queue, Priority Queue, Map, MultiMap, Unordered Map, Set, MultiSet, Unordered Set, Algorithms.
- [**STRING**](STRING/) — Basics, Length, Palindrome Check, Permutation in String, Custom String Class.
- [**TRIES**](TRIES/) — Trie implementation, Insert/Search/StartsWith, Longest Common Prefix, Word Search II, Max XOR (Binary Trie).
- [**TWO-POINTERS**](TWO-POINTERS/) — Two Sum II, 3Sum, 4Sum, Container With Most Water, Trapping Rain Water, Remove Duplicates, Sort Colors, Linked List Cycle.

## Goals

- **Develop algorithmic intuition**: Enhance pattern recognition and logical deduction to solve complex problems efficiently.
- **Master structural foundations**: Deepen understanding of core data structures and their time-space tradeoffs.
- **Build cognitive endurance**: Sharpen analytical thinking to excel in high-pressure technical interviews and real-world engineering.
