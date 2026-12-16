// APPROACH 1: RECURSION WITH MEMOIZATION
// TC: O(N^2)
// SC: O(N) + O(N)
class Solution {
    bool isPalindrome(int l, int r, string &s) {
        while (l < r) {
            if (s[l] != s[r]) return false;
            l++; r--;
        }

        return true;
    }

    int solve(int i, string &s, int n, vector<int> &dp) {
        if (i >= n) return 0;

        if (dp[i] != -1) return dp[i];

        int minCost = INT_MAX;
        for (int idx = i; idx < n; idx++) {
            if (isPalindrome(i, idx, s)) {
                int cost = 1 + solve(idx + 1, s, n, dp);
                minCost = min(cost, minCost);
            }
        }

        return dp[i] = minCost;
    }
public:
    int minCut(string s) {
        int n = s.length();
        vector<int> dp(n, -1);
        return solve(0, s, n, dp) - 1;
    }
};

// APPROACH 2: DP TABULATION
// TC: O(N^2)
// SC: O(N)
class Solution {
    bool isPalindrome(int l, int r, string &s) {
        while (l < r) {
            if (s[l] != s[r]) return false;
            l++; r--;
        }

        return true;
    }
public:
    int minCut(string s) {
        int n = s.length();
        vector<int> dp(n + 1, 0);

        for (int i = n - 1; i >= 0; i--) {
            int minCost = INT_MAX;
            for (int j = i; j < n; j++) {
                if (isPalindrome(i, j, s)) {
                    int cost = 1 + dp[j + 1];
                    minCost = min(cost, minCost);
                }
            }
            dp[i] = minCost;
        }

        return dp[0] - 1;
    }
};
