// APPROACH 1: RECURSION WITH MEMOIZATION
// TC: O(N.M)
// SC: O(N.M) + O(N + M)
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

// APPROACH 3: DP TABULATION WITH SPACE OPTIMIZATION
// TC: O(N.M)
// SC: O(M)
class Solution {
    int mod = 1e9;
public:
    int numDistinct(string s, string t) {
        int n = s.size();
        int m = t.size();
        vector<int> dp(m + 1, 0);
        dp[0] = 1;

        for (int i = 1; i <= n; i++) {
            vector<int> temp(m + 1, 0);
            temp[0] = 1;
            for (int j = 1; j <= m; j++) {
                int cnt = 0;
                if (s[i - 1] == t[j - 1]) cnt = cnt % mod + dp[j - 1] % mod;
                cnt = cnt % mod + dp[j] % mod;
                temp[j] = cnt % mod;
            }
            dp = temp;
        }

        return dp[m];
    }
};

// APPROACH 4: DP TABULATION WITH SPACE OPTIMIZATION USING ONLY ONE ARRAY
// TC: O(N.M)
// SC: O(M)
class Solution {
    int mod = 1e9;
public:
    int numDistinct(string s, string t) {
        int n = s.size();
        int m = t.size();
        vector<int> dp(m + 1, 0);
        dp[0] = 1;

        for (int i = 1; i <= n; i++) {
            for (int j = m; j >= 1; j--) {
                int cnt = 0;
                if (s[i - 1] == t[j - 1]) cnt = cnt % mod + dp[j - 1] % mod;
                cnt = cnt % mod + dp[j] % mod;
                dp[j] = cnt % mod;
            }
        }

        return dp[m];
    }
};
