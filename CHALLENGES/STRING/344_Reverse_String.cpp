#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stack>
#include <string>
#include <utility>
#include <vector>

// LeetCode 344. Reverse String
// https://leetcode.com/problems/reverse-string/
// Reverse the given vector of characters in place using O(1) extra memory.
// s has 1 to 100,000 printable ASCII characters. Spaces and case matter.

// Two pointers (LeetCode submission). O(n) time, O(1) extra space.
class Solution {
 public:
  void reverseString(std::vector<char>& s) {
    if (s.empty()) return;
    std::size_t left = 0, right = s.size() - 1;
    while (left < right) {
      // Characters outside [left, right] are already in their final positions.
      std::swap(s[left], s[right]);
      ++left;
      --right;
    }
    // "hello" -> "oellh" -> "olleh". The middle 'l' already belongs there.
    // Swapping a valid character with itself is safe. The strict < skips it.
  }
};

// Mirror indices. O(n) time, O(1) extra space.
// Index i pairs with n - 1 - i. Stop halfway because visiting both halves
// would swap every pair twice and restore the original order.
void reverseMirrored(std::vector<char>& s) {
  for (std::size_t i = 0; i < s.size() / 2; ++i) {
    std::swap(s[i], s[s.size() - 1 - i]);
  }
}

// Standard library. O(n) time, O(1) extra space.
// end() is one past the last character. reverse swaps pairs in [begin, end).
void reverseLibrary(std::vector<char>& s) {
  std::reverse(s.begin(), s.end());
}

// Additional approaches for revision. Each uses O(n) extra space and
// therefore exceeds the problem's O(1) memory limit.

// Recursion. O(n) time. Each call fixes one pair, leaving a smaller range.
// About n/2 nested calls can exhaust the call stack on large inputs.
void reverseRecursive(std::vector<char>& s, std::size_t left = 0) {
  if (left >= s.size() / 2) return;
  std::swap(s[left], s[s.size() - 1 - left]);
  reverseRecursive(s, left + 1);
}

// Reverse copy. O(n) time. Read from a snapshot so writes to the front
// cannot overwrite characters that are still needed at the back.
void reverseWithCopy(std::vector<char>& s) {
  const std::vector<char> original = s;
  std::reverse_copy(original.begin(), original.end(), s.begin());
}

// Explicit stack. O(n) time. The last character pushed is the first popped.
void reverseWithStack(std::vector<char>& s) {
  std::stack<char> pending;
  for (char ch : s) pending.push(ch);
  for (char& ch : s) {
    ch = pending.top();
    pending.pop();
  }
}

int main() {
  const std::vector<std::pair<std::string, std::string>> examples = {
      {"hello", "olleh"}, {"Hannah", "hannaH"}, {"a", "a"},
      {"ab", "ba"}, {"a b!", "!b a"}, {"", ""}};

  for (const auto& example : examples) {
    const std::vector<char> input(example.first.begin(), example.first.end());
    const std::vector<char> expected(example.second.begin(), example.second.end());
    auto check = [&](const char* name, auto reverseMethod) {
      auto actual = input;
      reverseMethod(actual);
      if (actual == expected) return true;
      std::cerr << name << " failed for '" << example.first << "'\n";
      return false;
    };
    if (!check("Two pointers", [](auto& s) { Solution().reverseString(s); }) ||
        !check("Mirror indices", reverseMirrored) ||
        !check("Standard library", reverseLibrary) ||
        !check("Recursion", [](auto& s) { reverseRecursive(s); }) ||
        !check("Reverse copy", reverseWithCopy) ||
        !check("Stack", reverseWithStack)) return 1;
  }
  std::cout << "All six methods passed every example.\n";
}
