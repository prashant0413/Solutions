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

// APPROACH 2: DP TABULATION
// TC: O(N.CAPACITY)
// SC: O(N.CAPACITY)
class Solution {
public:
    int knapSack(vector<int>& val, vector<int>& wt, int capacity) {
        int n = wt.size();
        vector<vector<int>> dp(n, vector<int>(capacity + 1, 0));
        
        for (int i = wt[0]; i <= capacity; i++) {
            dp[0][i] = i / wt[0] * val[0];
        }
        
        for (int i = 1; i < n; i++) {
            for (int k = 0; k <= capacity; k++) {
                int notPick = dp[i - 1][k];
                int pick = -1e9;
                if (wt[i] <= k) pick = val[i] + dp[i][k - wt[i]];
                dp[i][k] = max(pick, notPick);
            }
        }
        
        return dp[n - 1][capacity];
    }
};

// APPROACH 3 DP TABULATION WITH SPACE OPTIMIZATION
// TC: O(N.CAPACITY)
// SC: O(CAPACITY)
class Solution {
public:
    int knapSack(vector<int>& val, vector<int>& wt, int capacity) {
        int n = wt.size();
        vector<int> dp(capacity + 1, 0);
        
        for (int i = wt[0]; i <= capacity; i++) {
            dp[i] = i / wt[0] * val[0];
        }
        
        for (int i = 1; i < n; i++) {
            vector<int> temp(capacity + 1, 0);
            for (int k = 0; k <= capacity; k++) {
                int notPick = dp[k];
                int pick = -1e9;
                if (wt[i] <= k) pick = val[i] + temp[k - wt[i]];
                temp[k] = max(pick, notPick);
            }
            dp = temp;
        }
        
        return dp[capacity];
    }
};
