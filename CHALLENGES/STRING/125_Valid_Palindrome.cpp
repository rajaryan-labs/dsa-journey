/*
 * LeetCode 125 - Valid Palindrome (Easy)
 * https://leetcode.com/problems/valid-palindrome/
 *
 * Given 1 to 200,000 printable ASCII characters, return true if the letters
 * and digits read the same in both directions, ignoring letter case.
 * "A man, a plan, a canal: Panama" -> "amanaplanacanalpanama" -> true
 * "race a car" -> "raceacar" -> false. A space alone becomes "" -> true.
 *
 * Pattern: two pointers moving inward, as in 344. Reverse String.
 * Here we compare each pair instead of swapping it. Punctuation can appear
 * on just one side, so each pointer must be able to move independently.
 *
 * Let n be the input length and m the number of letters and digits.
 * All six methods take O(n) worst-case time.
 *
 * Method                      Extra space       Modifies input?
 * Two pointers (submit)       O(1)              No
 * Filter and reverse          O(m)              No
 * Filter and mirror indices   O(m)              No
 * Stack                       O(m)              No
 * Recursive pair checks       O(m)              No
 * In-place compaction         O(1)              Yes
 */

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <iostream>
#include <stack>
#include <string>
#include <utility>
#include <vector>

using namespace std;

class Solution {
 public:
  bool isPalindrome(const string& s) {
    size_t left = 0, right = s.size();  // Unchecked range is [left, right).
    while (left < right) {
      // Every pair outside the range already matched. Skipping punctuation
      // cannot change the sequence of letters and digits still to compare.
      const unsigned char first = s[left], last = s[right - 1];
      if (!isalnum(first)) {
        ++left;
      } else if (!isalnum(last)) {
        --right;
      } else {
        // These two characters must be partners. A mismatch is final.
        if (tolower(first) != tolower(last)) return false;
        ++left;
        --right;
      }
    }
    // "A,bA!" -> skip '!' -> match 'A' with 'A' -> skip ',' -> 'b' is
    // its own partner. An input made entirely of punctuation also succeeds.
    return true;
  }
};

// Keep digits too. Using isalpha would wrongly accept "0P" by dropping '0'.
// Pass unsigned char to <cctype> so negative char values cannot reach it.
string normalize(const string& s) {
  string clean;
  for (unsigned char ch : s) {
    if (isalnum(ch)) clean.push_back(static_cast<char>(tolower(ch)));
  }
  return clean;
}

// Direct translation of the definition. Keep the original cleaned string
// so we have something to compare against after reversing the copy.
bool byReverse(const string& s) {
  const string clean = normalize(s);
  string reversed = clean;
  reverse(reversed.begin(), reversed.end());
  return clean == reversed;
}

// Once punctuation is gone, index i always pairs with m - 1 - i.
// Stop halfway to avoid checking pairs twice or comparing the center.
bool byMirror(const string& s) {
  const string clean = normalize(s);
  for (size_t i = 0; i < clean.size() / 2; ++i) {
    if (clean[i] != clean[clean.size() - 1 - i]) return false;
  }
  return true;
}

// A stack supplies the valid characters in reverse order on the second pass.
// Both passes keep exactly the same characters, so each pop has a matching push.
bool byStack(const string& s) {
  stack<char> lettersAndDigits;
  for (unsigned char ch : s) {
    if (isalnum(ch)) lettersAndDigits.push(static_cast<char>(tolower(ch)));
  }
  for (unsigned char ch : s) {
    if (!isalnum(ch)) continue;
    if (tolower(ch) != lettersAndDigits.top()) return false;
    lettersAndDigits.pop();
  }
  return true;
}

// Check mirror pairs whose LEFT indices are in [begin, end). Recursing one
// pair at a time could need 100,000 nested calls. Splitting the pair indices
// in half keeps the call depth logarithmic while still checking each pair once.
bool checkPairs(const string& clean, size_t begin, size_t end) {
  if (begin == end) return true;
  if (end - begin == 1) return clean[begin] == clean[clean.size() - 1 - begin];
  const size_t mid = begin + (end - begin) / 2;
  return checkPairs(clean, begin, mid) && checkPairs(clean, mid, end);
}

bool byRecursion(const string& s) {
  const string clean = normalize(s);
  return checkPairs(clean, 0, clean.size() / 2);
}

// The write index never overtakes the read index, so no unread data is lost.
// Use this variant when the caller also wants the normalized string.
bool byCompaction(string& s) {
  size_t write = 0;
  for (unsigned char ch : s) {
    if (isalnum(ch)) s[write++] = static_cast<char>(tolower(ch));
  }
  s.resize(write);
  return equal(s.begin(), s.begin() + s.size() / 2, s.rbegin());
}

// Local driver. Submit the includes, using declaration and Solution class.
int main() {
  const vector<pair<string, bool>> examples = {
      {"A man, a plan, a canal: Panama", true},
      {"race a car", false},
      {" ", true},
      {"", true},
      {"!.,?!", true},
      {"A,bA!", true},
      {"0P", false},
      {"1a, A1", true},
      {"12:31", false},
      {"ab_a", true},
      {string(200000, '!'), true},
      {string(200000, 'a'), true},
      {string(99999, 'a') + "bc" + string(99999, 'a'), false},
  };

  for (size_t i = 0; i < examples.size(); ++i) {
    const auto& example = examples[i];
    auto check = [&](const char* name, bool result) {
      if (result == example.second) return true;
      cerr << name << " failed case " << i + 1 << '\n';
      return false;
    };
    string copy = example.first;  // Only compaction changes its argument.
    if (!check("Two pointers", Solution().isPalindrome(example.first)) ||
        !check("Reverse", byReverse(example.first)) ||
        !check("Mirror", byMirror(example.first)) ||
        !check("Stack", byStack(example.first)) ||
        !check("Recursion", byRecursion(example.first)) ||
        !check("Compaction", byCompaction(copy))) return 1;
  }
  cout << "All six methods passed " << examples.size() << " cases.\n";
}
