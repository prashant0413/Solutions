// APPROACH 1: RECURSION WITH MEMOIZATION
// TC: O(AMOUNT.N)
// SC: O(AMOUNT) + O(AMOUNT.N)
class Solution {
    int solve(int i, vector<int> &coins, int amount, vector<vector<int>> &dp) {
        if (i == 0) {
            if (amount % coins[i] == 0) return amount / coins[i];
            return 1e9;
        }

        if (dp[i][amount] != -1e9) return dp[i][amount];

        int notTake = solve(i - 1, coins, amount, dp);
        int take = 1e9;
        if (coins[i] <= amount) take = 1 + solve(i, coins, amount - coins[i], dp);

        return dp[i][amount] = min(notTake, take);
    }
public:
    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();
        vector<vector<int>> dp(n, vector<int>(amount + 1, -1e9));
        int ans = solve(n - 1, coins, amount, dp);
        return ans == 1e9 ? -1 : ans;
    }
};

// APPROACH 2: DP TABULATION
// TC: O(N.AMOUNT)
// SC: O(N.AMOUNT)
class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();
        vector<vector<int>> dp(n, vector<int>(amount + 1, 1e9));

        dp[0][0] = 0;
        for (int i = coins[0]; i <= amount; i += coins[0]) dp[0][i] = i / coins[0];

        for (int i = 1; i < n; i++) {
            for (int k = 0; k <= amount; k++) {
                int notTake = dp[i - 1][k];
                int take = 1e9;
                if (coins[i] <= k) take = 1 + dp[i][k - coins[i]];
                dp[i][k] = min(notTake, take);
            }
        }

        int ans = dp[n - 1][amount];
        return ans >= 1e9 ? -1 : ans;
    }
};

// APPROACH 3: DP TABULATION WITH SPACE OPTIMIZATION
// TC: O(N.AMOUNT)
// SC: O(N.AMOUNT)
class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();
        vector<int> dp(amount + 1, 1e9);

        dp[0] = 0;
        for (int i = coins[0]; i <= amount; i += coins[0]) dp[i] = i / coins[0];

        for (int i = 1; i < n; i++) {
            vector<int> temp(amount + 1, 1e9);
            for (int k = 0; k <= amount; k++) {
                int notTake = dp[k];
                int take = 1e9;
                if (coins[i] <= k) take = 1 + temp[k - coins[i]];
                temp[k] = min(notTake, take);
            }
            dp = temp;
        }

        int ans = dp[amount];
        return ans >= 1e9 ? -1 : ans;
    }
};
