// APPROACH 1: RECURSION WITH MEMOIZATION
// TC: O(N^2)
// SC: O(N) + O(N)
class Solution {
    int solve(int i, vector<int> &arr, int k, int n, vector<int> &dp) {
        if (i == n) return 0;

        if (dp[i] != -1) return dp[i];

        int idx = i;
        int maxSum = 0;
        int maxi = arr[i];
        while (idx < n && k >= (idx - i + 1)) {
            maxi = max(maxi, arr[idx]);
            int sum = maxi * (idx - i + 1) + solve(idx + 1, arr, k, n, dp);
            maxSum = max(maxSum, sum);
            idx++;
        }

        return dp[i] = maxSum;
    }
public:
    int maxSumAfterPartitioning(vector<int>& arr, int k) {
        int n = arr.size();
        vector<int> dp(n, -1);
        return solve(0, arr, k, n, dp);
    }
};

// APPROACH 2: DP TABULATION
// TC: O(N^2)
// SC: O(N)
class Solution {
public:
    int maxSumAfterPartitioning(vector<int>& arr, int k) {
        int n = arr.size();
        vector<int> dp(n + 1, 0);

        for (int i = n - 1; i >= 0; i--) {
            int idx = i;
            int maxSum = 0;
            int maxi = arr[i];
            while (idx < n && k >= (idx - i + 1)) {
                maxi = max(maxi, arr[idx]);
                int sum = maxi * (idx - i + 1) + dp[idx + 1];
                maxSum = max(maxSum, sum);
                idx++;
            }

            dp[i] = maxSum;
        }

        return dp[0];
    }
};
