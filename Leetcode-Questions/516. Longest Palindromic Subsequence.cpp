// APPROACH 1: USING LONGEST COMMON SUBSEQUENCE TECHNIQUE
// TC: O(N^2)
// SC: O(N^2) + O(2N)
class Solution {
    int solve(int i, int j, string &s1, string &s2, vector<vector<int>> &dp) {
        if (i < 0 || j < 0) return 0;

        if (dp[i][j] != -1) return dp[i][j];

        if (s1[i] == s2[j]) return dp[i][j] = 1 + solve(i - 1, j - 1, s1, s2, dp);
        return dp[i][j] = max(solve(i, j - 1, s1, s2, dp), solve(i - 1, j, s1, s2, dp));
    }
public:
    int lcs(string &s) {
        int n = s.length();
        string rev = s;
        reverse(rev.begin(), rev.end());
        
        vector<vector<int>> dp(n, vector<int>(n, -1));
        return solve(n - 1, n - 1, s, rev, dp);
    }

    int longestPalindromeSubseq(string s) {
        return lcs(s);
    }
};
