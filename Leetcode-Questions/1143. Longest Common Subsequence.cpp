// APPROACH 1: RECURSION WITH MEMOIZATION
// TC: O(M.N)
// SC: O(M + N) + O(M.N)
class Solution {
    int solve(int i, int j, string &s1, string &s2, vector<vector<int>> &dp) {
        if (i < 0 || j < 0) return 0;

        if (dp[i][j] != -1) return dp[i][j];

        if (s1[i] == s2[j]) {
            return dp[i][j] = 1 + solve(i - 1, j - 1, s1, s2, dp);
        }

        return dp[i][j] = max(solve(i, j - 1, s1, s2, dp), solve(i - 1, j, s1, s2, dp));
    }
public:
    int longestCommonSubsequence(string s1, string s2) {
        int n1 = s1.size();
        int n2 = s2.size();
        vector<vector<int>> dp(n1, vector<int>(n2, -1));
        return solve(n1 - 1, n2 - 1, s1, s2, dp);
    }
};

// APPROACH 2: DP TABULATION
// TC: O(N.M)
// SC: O(N.M)
class Solution {
public:
    int longestCommonSubsequence(string s1, string s2) {
        int n = s1.size();
        int m = s2.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (s1[i - 1] == s2[j - 1]) {
                    dp[i][j] = 1 + dp[i - 1][j - 1];
                } else {
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
                }
            }
        }

        return dp[n][m];
    }
};

// APPROACH 3: DP TABULATION WITH SPACE OPTIMIZATION
// TC: O(N.M)
// SC: O(M)
class Solution {
public:
    int longestCommonSubsequence(string s1, string s2) {
        int n = s1.size();
        int m = s2.size();
        vector<int> dp(m + 1, 0);

        for (int i = 1; i <= n; i++) {
            vector<int> temp(m + 1, 0);
            for (int j = 1; j <= m; j++) {
                if (s1[i - 1] == s2[j - 1]) {
                    temp[j] = 1 + dp[j - 1];
                } else {
                    temp[j] = max(dp[j], temp[j - 1]);
                }
            }
            dp = temp;
        }

        return dp[m];
    }
};
