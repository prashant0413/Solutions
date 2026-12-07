// APPROACH 1: RECURSION WITH MEMOIZATION
// TC: O(N.M)
// SC: O(N.M) + o(N + M)
class Solution {
    int solve(int i, int j, string &s, string &t, vector<vector<int>> &dp) {
        if (j < 0) return 1;
        if (i < 0) return 0;

        if (dp[i][j] != -1) return dp[i][j];

        int cnt = 0;
        if (s[i] == t[j]) cnt += solve(i - 1, j - 1, s, t, dp);
        cnt += solve(i - 1, j, s, t, dp);
        return dp[i][j] = cnt; 
    }
public:
    int numDistinct(string s, string t) {
        int n = s.size();
        int m = t.size();
        vector<vector<int>> dp(n, vector<int>(m, -1));
        return solve(n - 1, m - 1, s, t, dp);
    }
};

// APPROACH 2: DP TABULATION
// TC: O(N.M)
// SC: O(N.M)
class Solution {
    int mod = 1e9;
public:
    int numDistinct(string s, string t) {
        int n = s.size();
        int m = t.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

        for (int i = 0; i <= n; i++) dp[i][0] = 1;

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                int cnt = 0;
                if (s[i - 1] == t[j - 1]) cnt = cnt % mod + dp[i - 1][j - 1] % mod;
                cnt = cnt % mod + dp[i - 1][j] % mod;
                dp[i][j] = cnt % mod;
            }
        }

        return dp[n][m];
    }
};
