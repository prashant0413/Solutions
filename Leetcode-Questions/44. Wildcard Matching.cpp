// APPROACH 1: RECURSION WITH MEMOIZATION
// TC: O(N.M)
// SC: O(N.M) + O(N + M)
class Solution {
    bool solve(int i, int j, string &s, string &p, vector<vector<int>> &dp) {
        if (i < 0 and j < 0) return true;
        if (j < 0) return false;
        if (i < 0) {
            for (int k = 0; k <= j; k++) {
                if (p[k] != '*') return false;
            }
            return true;
        }

        if (dp[i][j] != -1) return dp[i][j];

        if (s[i] == p[j] || p[j] == '?') return dp[i][j] = solve(i - 1, j - 1, s, p, dp);
        if (p[j] == '*') return dp[i][j] = solve(i - 1, j, s, p, dp) or solve(i, j - 1, s, p, dp);
        return dp[i][j] = false;
    }
public:
    bool isMatch(string s, string p) {
        int n = s.length();
        int m = p.length();
        vector<vector<int>> dp(n, vector<int>(m, -1));
        return solve(n - 1, m - 1, s, p, dp);
    }
};
