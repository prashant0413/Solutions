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

// APPROACH 2: DP TABULATION
// TC: O(N.W)
// SC: O(N.W)
class Solution {
public:
    int knapsack(int W, vector<int> &val, vector<int> &wt) {
        int n = val.size();
        vector<vector<int>> dp(n, vector<int>(W + 1, 0));
        
        for (int i = wt[0]; i <= W; i++) dp[0][i] = val[0];
        
        for (int i = 1; i < n; i++) {
            for (int k = 0; k <= W; k++) {
                int take = 0;
                if (wt[i] <= k) take = val[i] + dp[i - 1][k - wt[i]];
                int notTake = dp[i - 1][k];
                dp[i][k] = max(take, notTake);
            }
        }
        
        return dp[n - 1][W];
    }
};

// APPROACH 3: DP TABULATION WITH SPACE OPTIMIZATION
// TC: O(N.W)
// SC: O(W)
class Solution {
public:
    int knapsack(int W, vector<int> &val, vector<int> &wt) {
        int n = val.size();
        vector<int> dp(W + 1, 0);
        
        for (int i = wt[0]; i <= W; i++) dp[i] = val[0];
        
        for (int i = 1; i < n; i++) {
            vector<int> temp(W + 1, 0);
            for (int k = 0; k <= W; k++) {
                int take = 0;
                if (wt[i] <= k) take = val[i] + dp[k - wt[i]];
                int notTake = dp[k];
                temp[k] = max(take, notTake);
            }
            dp = temp;
        }
        
        return dp[W];
    }
};

// APPROACH 4: DP TABULATION WITH SPACE OPTIMIZATION (ONLY SINGLE ARRAY)
// TC: O(N.W)
// SC: O(W)
class Solution {
public:
    int knapsack(int W, vector<int> &val, vector<int> &wt) {
        int n = val.size();
        vector<int> dp(W + 1, 0);
        
        for (int i = wt[0]; i <= W; i++) dp[i] = val[0];
        
        for (int i = 1; i < n; i++) {
            for (int k = W; k >= 0; k--) {
                int take = 0;
                if (wt[i] <= k) take = val[i] + dp[k - wt[i]];
                int notTake = dp[k];
                dp[k] = max(take, notTake);
            }
        }
        
        return dp[W];
    }
};
