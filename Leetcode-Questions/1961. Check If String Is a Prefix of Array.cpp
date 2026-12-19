// APPROACH 1: BRUTE FORCE
// TC: O(N)
// SC: O(N)
class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        if (words[0][0] != s[0]) return false;

        string word = "";
        for (auto it: words) {
            if (word.length() > s.length()) return false;
            if (word.length() == s.length()) break;
            word += it;
        }

        if (word.length() < s.length() || word.length() > s.length()) return false;

        for (int i = 0; i < s.length(); i++) {
            if (s[i] != word[i]) return false;
        }

        return true;
    }
};
