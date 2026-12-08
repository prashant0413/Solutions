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

// APPROACH 2: DP TABULATION
// TC: O(N.M)
// SC: O(N.M)
class Solution {
public:
    bool isMatch(string s, string p) {
        int n = s.length();
        int m = p.length();
        vector<vector<bool>> dp(n + 1, vector<bool>(m + 1, false));
        
        dp[0][0] = true;
        
        for (int i = 1; i <= n; i++) dp[i][0] = false;

        for (int j = 1; j <= m; j++) {
            dp[0][j] = true;
            for (int k = 1; k <= j; k++) {
                if (p[k - 1] != '*') {
                    dp[0][j] = false;
                    break;
                } 
            }
        }

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (s[i - 1] == p[j - 1] || p[j - 1] == '?') {
                    dp[i][j] = dp[i - 1][j - 1];
                } else if (p[j - 1] == '*') {
                    dp[i][j] = dp[i - 1][j] || dp[i][j - 1];
                } else {
                    dp[i][j] = false;
                }
            }
        }

        return dp[n][m];
    }
};

// APPROACH 3: DP TABULATION WITH SPACE OPTIMIZATION
// TC: O(N.M)
// SC: O(2M)
class Solution {
public:
    bool isMatch(string s, string p) {
        int n = s.length();
        int m = p.length();
        vector<bool> dp(m + 1, false);
        dp[0] = true;

        for (int j = 1; j <= m; j++) {
            dp[j] = true;
            for (int k = 1; k <= j; k++) {
                if (p[k - 1] != '*') {
                    dp[j] = false;
                    break;
                } 
            }
        }

        for (int i = 1; i <= n; i++) {
            vector<bool> temp(m + 1, false);
            for (int j = 1; j <= m; j++) {
                if (s[i - 1] == p[j - 1] || p[j - 1] == '?') {
                    temp[j] = dp[j - 1];
                } else if (p[j - 1] == '*') {
                    temp[j] = dp[j] || temp[j - 1];
                } else {
                    temp[j] = false;
                }
            }
            dp = temp;
        }

        return dp[m];
    }
};
