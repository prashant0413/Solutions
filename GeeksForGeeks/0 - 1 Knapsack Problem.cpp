// APPROACH 1: RECURSION WITH MEMOIZATION
// TC: O(N.W)
// SC: O(N) + O(N.W)
class Solution {
    int solve(int i, vector<int> &val, vector<int> &wt, int n, int W, vector<vector<int>> &dp) {
        if (i == n) return 0;
        
        if (dp[i][W] != -1e9) return dp[i][W];
        
        int take = 0;
        if (wt[i] <= W) take = val[i] + solve(i + 1, val, wt, n, W - wt[i], dp);
        int notTake = solve(i + 1, val, wt, n, W, dp);
        
        return dp[i][W] = max(take, notTake);
    }
public:
    int knapsack(int W, vector<int> &val, vector<int> &wt) {
        int n = val.size();
        vector<vector<int>> dp(n, vector<int>(W + 1, -1e9));
        return solve(0, val, wt, n, W, dp);
    }
};
