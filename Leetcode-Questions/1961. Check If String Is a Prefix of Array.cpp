// APPROACH 1: BRUTE FORCE
// TC: O(N)
// SC: O(N)
class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        if (words[0][0] != s[0]) return false;

        string word = "";
        for (auto it: words) {
            word += it;
            if (word.length() > s.length()) return false;
            if (word.length() == s.length()) {
                return word == s;
            }
        }

        return false;
    }
};
