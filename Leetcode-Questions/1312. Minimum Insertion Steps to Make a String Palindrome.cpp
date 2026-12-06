// APPROACH 1: LONGEST PALINDROMIC SUBSEQUENCE TECHNIQUE
// TC: O(N^2)
// SC: O(N)
class Solution {
    int lcs(string &s1, string &s2) {
        int n = s1.size();

        vector<int> dp(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            vector<int> temp(n + 1, 0);
            for (int j = 1; j <= n; j++) {
                if (s1[i - 1] == s2[j - 1]) temp[j] = 1 + dp[j - 1];
                else temp[j] = max(temp[j - 1], dp[j]);
            }
            dp = temp;
        }

        return dp[n];
    }

    int lps(string &s) {
        string rev = s;
        reverse(rev.begin(), rev.end());
        return lcs(s, rev);
    }
public:
    int minInsertions(string s) {
        return s.length() - lps(s);
    }
};
