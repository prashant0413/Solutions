// APPROACH 1: USING LONGEST COMMON SUBSEQUENCE RECURSION TECHNIQUE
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

// APPROACH 2: USING LONGEST COMMON SUBSEQUENCE TABULATION TECHNIQUE
// TC: O(N^2)
// SC: O(N^2)
class Solution {
public:
    int lcs(string &s1) {
        int n = s1.length();
        string s2 = s1;
        reverse(s2.begin(), s2.end());
        
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (s1[i - 1] == s2[j - 1]) dp[i][j] = 1 + dp[i - 1][j - 1];
                else dp[i][j] = max(dp[i][j - 1], dp[i - 1][j]);
            }
        }
        return dp[n][n];
    }

    int longestPalindromeSubseq(string s) {
        return lcs(s);
    }
};

// APPROACH 3: USING LONGEST COMMON SUBSEQUENCE TABULATION TECHNIQUE WITH SPACE OPTIMIZATION
// TC: O(N^2)
// SC: O(N)
class Solution {
public:
    int lcs(string &s1) {
        int n = s1.length();
        string s2 = s1;
        reverse(s2.begin(), s2.end());
        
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

    int longestPalindromeSubseq(string s) {
        return lcs(s);
    }
};
