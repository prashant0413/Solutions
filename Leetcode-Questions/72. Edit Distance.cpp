// APPROACH 1: RECURSION WITH MEMOIZATION
// TC: O(N.M)
// SC: O(N.M) + O(N + M)
class Solution {
    int solve(int i, int j, string &word1, string &word2, vector<vector<int>> &dp) {
        if (i < 0) return j + 1;
        if (j < 0) return i + 1;

        if (dp[i][j] != -1) return dp[i][j];

        if (word1[i] == word2[j]) return dp[i][j] = solve(i - 1, j - 1, word1, word2, dp);
        return dp[i][j] = 1 + min(
            solve(i, j - 1, word1, word2, dp),
            min(solve(i - 1, j, word1, word2, dp), solve(i - 1, j - 1, word1, word2, dp))
        );
    }
public:
    int minDistance(string word1, string word2) {
        int n = word1.size();
        int m = word2.size();
        vector<vector<int>> dp(n, vector<int>(m, -1));
        return solve(n - 1, m - 1,  word1, word2, dp);
    }
};

// APPROACH 2: DP TABULATION
// TC: O(N.M)
// SC: O(N.M)
class Solution {
public:
    int minDistance(string word1, string word2) {
        int n = word1.size();
        int m = word2.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

        for (int i = 0; i <= n; i++) dp[i][0] = i;
        for (int j = 1; j <= m; j++) dp[0][j] = j;

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (word1[i - 1] == word2[j - 1]) dp[i][j] = dp[i - 1][j - 1];
                else {
                    dp[i][j] = 1 + min(dp[i][j - 1], min(dp[i - 1][j], dp[i - 1][j - 1]));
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
    int minDistance(string word1, string word2) {
        int n = word1.size();
        int m = word2.size();
        vector<int> dp(m + 1, 0);

        for (int j = 1; j <= m; j++) dp[j] = j;

        for (int i = 1; i <= n; i++) {
            vector<int> temp(m + 1, 0);
            temp[0] = i;
            for (int j = 1; j <= m; j++) {
                if (word1[i - 1] == word2[j - 1]) temp[j] = dp[j - 1];
                else {
                    temp[j] = 1 + min(temp[j - 1], min(dp[j], dp[j - 1]));
                }
            }
            dp = temp;
        }

        return dp[m];
    }
};
