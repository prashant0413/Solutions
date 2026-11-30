// UNBOUNDED KNAPSACK

// APPROACH 1: RECURSION WITH MEMOIZATION
// TC: O(N.CAPACITY)
// SC: O(CAPACITY) + O(N.CAPACITY)
class Solution {
    int solve(int i, vector<int> &val, vector<int> &wt, int capacity, vector<vector<int>> &dp) {
        if (i == 0) {
            if (wt[i] <= capacity) return capacity / wt[i] * val[i];
            return 0;
        }
        
        if (dp[i][capacity] != -1) return dp[i][capacity];
        
        int notTake = solve(i - 1, val, wt, capacity, dp);
        int take = -1e9;
        if (wt[i] <= capacity) take = val[i] + solve(i, val, wt, capacity - wt[i], dp);
        
        return dp[i][capacity] = max(notTake, take);
    }
public:
    int knapSack(vector<int>& val, vector<int>& wt, int capacity) {
        int n = wt.size();
        vector<vector<int>> dp(n, vector<int>(capacity + 1, -1));
        return solve(n - 1, val, wt, capacity, dp);
    }
};
