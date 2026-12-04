// APPROACH 1: BRUTE FORCE
// TC: O(N)
// SC: O(1)
class Solution {
public:
    int firstMatchingIndex(string s) {
        int n = s.length();

        for (int i = 0; i < n; i++) {
            if (s[i] == s[n - i - 1]) return i;
        }

        return -1;
    }
};
