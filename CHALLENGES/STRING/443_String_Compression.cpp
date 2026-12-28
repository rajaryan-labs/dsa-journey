#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// LeetCode 443. String Compression
// https://leetcode.com/problems/string-compression/
// Write each consecutive run into chars as its character followed by its
// decimal count. Omit the count for a singleton. Return the number of
// characters written. Only that prefix of chars is part of the answer.
// Input length is 1..2000. Digits and symbols can also be input characters.
//
// Worked example: two 'a's, one 'b', twelve 'a's, and one '!'.
//   Run        Prefix after writing the run       Length
//   aa         a2                                   2
//   b          a2b                                  3
//   a x 12     a2ba12                               6
//   !          a2ba12!                              7
// The two 'a' runs stay separate. The count 12 occupies two slots.

class Solution {
  // Return the first index past the run that starts at begin.
  static int runEnd(const vector<char>& chars, int begin) {
    int end = begin + 1;
    while (end < static_cast<int>(chars.size()) && chars[end] == chars[begin]) {
      ++end;
    }
    return end;
  }

  // Write decimal digits from highest place to lowest. A singleton needs
  // zero digits. Testing against count / 10 keeps the divisor in range.
  static int writeCount(vector<char>& chars, int write, int count) {
    if (count == 1) return write;
    int place = 1;
    while (place <= count / 10) place *= 10;
    while (place > 0) {
      chars[write++] = static_cast<char>('0' + (count / place) % 10);
      place /= 10;
    }
    return write;
  }

 public:
  // 1. Two pointers with in-place digit reversal (LeetCode entry point).
  // O(n) time, O(1) extra space. A run of length r >= 2 occupies at most
  // r slots after encoding, so write never overwrites unread input.
  int compress(vector<char>& chars) {
    int write = 0;
    for (int read = 0; read < static_cast<int>(chars.size());) {
      const int end = runEnd(chars, read);
      int count = end - read;
      chars[write++] = chars[read];
      if (count > 1) {
        const int digitStart = write;
        while (count > 0) {
          chars[write++] = static_cast<char>('0' + count % 10);
          count /= 10;
        }
        reverse(chars.begin() + digitStart, chars.begin() + write);
      }
      read = end;
    }
    return write;
  }

  // 2. Detect a run at its last character and emit digits by place value.
  // O(n) time, O(1) extra space. For 102 the divisors 100, 10 and 1
  // produce '1', '0' and '2' directly in reading order.
  int byPlaceValue(vector<char>& chars) {
    int write = 0;
    int start = 0;
    for (int i = 0; i < static_cast<int>(chars.size()); ++i) {
      if (i + 1 < static_cast<int>(chars.size()) && chars[i] == chars[i + 1]) continue;
      chars[write++] = chars[i];
      write = writeCount(chars, write, i - start + 1);
      start = i + 1;
    }
    return write;
  }

  // 3. Screenshot approach. Scan the run, convert its count to a string,
  // and copy the digits back. O(n) time. The temporary holds as many
  // digits as the longest count (at most four for this problem).
  int byStringConversion(vector<char>& chars) {
    int write = 0;
    for (int read = 0; read < static_cast<int>(chars.size());) {
      const int end = runEnd(chars, read);
      const int count = end - read;
      chars[write++] = chars[read];
      if (count > 1) {
        for (char digit : to_string(count)) chars[write++] = digit;
      }
      read = end;
    }
    return write;
  }

  // 4. Erase unused slots immediately after encoding each run.
  // O(n^2) worst-case time from shifting the suffix, O(1) extra space.
  int byErasing(vector<char>& chars) {
    int start = 0;
    while (start < static_cast<int>(chars.size())) {
      const int end = runEnd(chars, start);
      const int next = writeCount(chars, start + 1, end - start);
      chars.erase(chars.begin() + next, chars.begin() + end);
      start = next;
    }
    return static_cast<int>(chars.size());
  }

  // 5. Buffered reference for comparison. Build the full encoding then
  // copy it back into chars. O(n) time and O(n) extra space.
  int byOutputBuffer(vector<char>& chars) {
    string encoded;
    for (int read = 0; read < static_cast<int>(chars.size());) {
      const int end = runEnd(chars, read);
      encoded.push_back(chars[read]);
      if (end - read > 1) encoded += to_string(end - read);
      read = end;
    }
    copy(encoded.begin(), encoded.end(), chars.begin());
    return static_cast<int>(encoded.size());
  }
};

// Local driver. Each method gets its own input and is checked on both the
// returned length and the corresponding prefix.
int main() {
  const vector<pair<string, string>> examples = {
      {"aabbccc", "a2b2c3"},
      {"aab" + string(12, 'a') + "!", "a2ba12!"},
      {"a", "a"}, {"abab", "abab"}, {"11!!!2", "12!32"},
      {string(9, 'x'), "x9"}, {string(10, 'x'), "x10"},
      {string(99, 'x'), "x99"}, {string(100, 'x'), "x100"},
      {string(102, 'x') + "y", "x102y"}, {string(2000, 'x'), "x2000"},
  };
  using Method = int (Solution::*)(vector<char>&);
  const vector<pair<string, Method>> methods = {
      {"Digit reversal", &Solution::compress}, {"Place value", &Solution::byPlaceValue},
      {"String conversion", &Solution::byStringConversion}, {"Erase", &Solution::byErasing},
      {"Output buffer", &Solution::byOutputBuffer},
  };
  Solution solution;
  for (const auto& method : methods) {
    for (const auto& example : examples) {
      vector<char> chars(example.first.begin(), example.first.end());
      const int length = (solution.*method.second)(chars);
      if (length != static_cast<int>(example.second.size()) ||
          chars.size() < example.second.size() ||
          !equal(example.second.begin(), example.second.end(), chars.begin())) {
        cerr << method.first << " failed for expected prefix " << example.second << '\n';
        return 1;
      }
    }
    cout << method.first << " passed all " << examples.size() << " examples\n";
  }
  return 0;
}
