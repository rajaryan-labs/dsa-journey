#include <iostream>
#include <string>
#include <vector>

using namespace std;

// LeetCode 1910. Remove All Occurrences of a Substring
// https://leetcode.com/problems/remove-all-occurrences-of-a-substring/
// Repeatedly erase the leftmost copy of part from s and return what survives.
// Both strings contain 1 to 1000 lowercase English letters.
// Let n = s.size() and m = part.size().

class Solution {
 public:
  // Knuth-Morris-Pratt (KMP) with a stack. O(n + m) time, O(n + m) space.
  string removeOccurrences(string s, string part) {
    if (part.size() > s.size()) return s;

    // prefix[i] is the length of the longest proper prefix of part[0..i]
    // that is also its suffix. On a mismatch, try that shorter match.
    vector<size_t> prefix(part.size(), 0);
    for (size_t i = 1; i < part.size(); ++i) {
      size_t matched = prefix[i - 1];
      while (matched > 0 && part[i] != part[matched]) {
        matched = prefix[matched - 1];
      }
      if (part[i] == part[matched]) ++matched;
      prefix[i] = matched;
    }

    // The first 'kept' characters of s hold the reduced output. Writes only
    // touch characters already read. matchedAt[depth] records how much of
    // part matches the suffix at that output depth.
    size_t kept = 0;
    vector<size_t> matchedAt(s.size() + 1, 0);
    for (char ch : s) {
      size_t matched = matchedAt[kept];
      while (matched > 0 && ch != part[matched]) {
        matched = prefix[matched - 1];
      }
      if (ch == part[matched]) ++matched;

      s[kept++] = ch;
      matchedAt[kept] = matched;
      // The previous output was match-free. A new match must end at ch,
      // so it is the leftmost match. Popping it restores the earlier state.
      if (matched == part.size()) kept -= part.size();
    }
    s.resize(kept);
    return s;
  }
};

// Direct simulation. Each search starts at the beginning so it can find
// matches formed across the last deletion. O(n^2) worst-case time.
string byFindAndErase(string s, const string& part) {
  size_t pos;
  while ((pos = s.find(part)) != string::npos) {
    s.erase(pos, part.size());
  }
  return s;
}

// String as a stack. Compare the last m characters after each append.
// O(n*m) time, O(n) space for the output buffer.
string bySuffixCheck(const string& s, const string& part) {
  string result;
  result.reserve(s.size());
  for (char ch : s) {
    result.push_back(ch);
    if (result.size() < part.size()) continue;
    const size_t start = result.size() - part.size();
    if (result.compare(start, part.size(), part) == 0) result.resize(start);
  }
  return result;
}

// Local driver. Submit the includes, using declaration and Solution class.
int main() {
  struct TestCase {
    string input;
    string part;
    string expected;
  };
  const vector<TestCase> cases = {
      {"daabcbaabcbc", "abc", "dab"},
      {"axxxxyyyyb", "xy", "ab"},
      {"ababa", "aba", "ba"},  // Removing the rightmost match would leave "ab".
      {"aabb", "ab", ""},      // The first deletion exposes a second match.
      {"aaab", "aab", "a"},    // Fall back to a shorter matching prefix.
      {"abc", "xyz", "abc"},
      {"ab", "abc", "ab"},
      {"abc", "abc", ""},
      {string(1000, 'a'), "a", ""},
  };
  for (const auto& test : cases) {
    if (Solution().removeOccurrences(test.input, test.part) != test.expected ||
        byFindAndErase(test.input, test.part) != test.expected ||
        bySuffixCheck(test.input, test.part) != test.expected) {
      cerr << "Failed to remove '" << test.part << "' from '" << test.input << "'\n";
      return 1;
    }
  }
  cout << "All three methods passed " << cases.size() << " cases.\n";
  return 0;
}
