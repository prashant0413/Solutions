// APPROACH 1: RECURSION WITH MEMOIZATION
// TC: O(N^N)
// SC: O(N) + O(N^2)
class Solution {
    int solve(int i, vector<int> &price, int N, vector<vector<int>> &dp) {
        if (i == 0) {
            return N * price[i];
        }
        
        if (dp[i][N] != -1) return dp[i][N];
        
        int notPick = solve(i - 1, price, N, dp);
        int pick = -1e9;
        int length = i + 1;
        if (length <= N) pick = price[i] + solve(i, price, N - length, dp);
        
        return dp[i][N] = max(notPick, pick);
    }
  public:
    int cutRod(vector<int> &price) {
        int n = price.size();
        vector<vector<int>> dp(n, vector<int>(n + 1, -1));
        return solve(n - 1, price, n, dp);
    }
};

// APPROACH 2: DP TABULATION
// TC: O(N^2)
// SC: O(N^2)
class Solution {
  public:
    int cutRod(vector<int> &price) {
        int n = price.size();
        vector<vector<int>> dp(n, vector<int>(n + 1, 0));
        
        for (int i = 1; i <= n; i++) {
            dp[0][i] = price[0] * i;
        }
        
        for (int i = 1; i < n; i++) {
            for (int N = 0; N <= n; N++) {
                int notPick = dp[i - 1][N];
                int pick = -1e9;
                int length = i + 1;
                if (length <= N) pick = price[i] + dp[i][N - length];
                
                dp[i][N] = max(notPick, pick);
            }
        }
        
        return dp[n - 1][n];
    }
};

// APPROACH 3: DP TABULATION WITH SPACE OPTIMIZATION
// TC: O(N^2)
// SC: O(N)
class Solution {
  public:
    int cutRod(vector<int> &price) {
        int n = price.size();
        vector<int> dp(n + 1, 0);
        
        for (int i = 1; i <= n; i++) {
            dp[i] = price[0] * i;
        }
        
        for (int i = 1; i < n; i++) {
            vector<int> temp(n + 1, 0);
            for (int N = 0; N <= n; N++) {
                int notPick = dp[N];
                int pick = -1e9;
                int length = i + 1;
                if (length <= N) pick = price[i] + temp[N - length];
                
                temp[N] = max(notPick, pick);
            }
            dp = temp;
        }
        
        return dp[n];
    }
};
