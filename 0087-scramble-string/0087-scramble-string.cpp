#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
private:
    unordered_map<string, bool> memo;

public:
    bool isScramble(string s1, string s2) {
        // Base case: identical strings are always valid scrambles
        if (s1 == s2) return true;
        
        int n = s1.length();
        // If lengths differ or length is 1 (and they weren't equal above), return false
        if (n != s2.length() || n <= 1) return false;

        // Create a unique key for memoization
        string key = s1 + "#" + s2;
        if (memo.find(key) != memo.end()) {
            return memo[key];
        }

        // Pruning: Check if both strings have the exact same character frequencies
        vector<int> count(26, 0);
        for (int i = 0; i < n; i++) {
            count[s1[i] - 'a']++;
            count[s2[i] - 'a']--;
        }
        for (int c : count) {
            if (c != 0) return memo[key] = false;
        }

        // Try splitting the string at every possible index i from 1 to n - 1
        for (int i = 1; i < n; i++) {
            // Case 1: Substrings are NOT swapped
            // s1[0..i-1] matches s2[0..i-1] AND s1[i..n-1] matches s2[i..n-1]
            bool noSwap = isScramble(s1.substr(0, i), s2.substr(0, i)) &&
                          isScramble(s1.substr(i), s2.substr(i));
            
            if (noSwap) return memo[key] = true;

            // Case 2: Substrings ARE swapped
            // s1[0..i-1] matches s2[n-i..n-1] AND s1[i..n-1] matches s2[0..n-i-1]
            bool swap = isScramble(s1.substr(0, i), s2.substr(n - i)) &&
                        isScramble(s1.substr(i), s2.substr(0, n - i));
            
            if (swap) return memo[key] = true;
        }

        return memo[key] = false;
    }
};
