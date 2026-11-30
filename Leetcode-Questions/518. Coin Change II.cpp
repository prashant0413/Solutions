// APPROACH 1: RECURSION WITH MEMOIZATION
// TC: O(N.AMOUNT)
// SC: O(N.AMOUNT) + O(AMOUNT)
class Solution {
    int solve(int i, vector<int> &coins, int amount, vector<vector<int>> &dp) {
        if (i == 0) {
            if (amount % coins[0] == 0) return 1;
            return 0;
        }

        if (dp[i][amount] != -1) return dp[i][amount];

        int cnt = 0;
        cnt += solve(i - 1, coins, amount, dp);
        if (coins[i] <= amount) cnt += solve(i, coins, amount - coins[i], dp);

        return dp[i][amount] = cnt;
    }
public:
    int change(int amount, vector<int>& coins) {
        int n = coins.size();
        vector<vector<int>> dp(n, vector<int>(amount + 1, -1));
        return solve(n - 1, coins, amount, dp);
    }
};

// APPROACH 2: DP TABULATION
// TC: O(N.AMOUNT)
// SC: O(N.AMOUNT)
class Solution {
public:
    int change(int amount, vector<int>& coins) {
        int n = coins.size();
        vector<vector<int>> dp(n, vector<int>(amount + 1, 0));

        for (int i = 0; i <= amount; i += coins[0]) dp[0][i] = 1;

        for (int i = 1; i < n; i++) {
            for (int k = 0; k <= amount; k++) {
                long long cnt = 0;
                cnt += dp[i - 1][k];
                if (coins[i] <= k) cnt += dp[i][k - coins[i]];
                dp[i][k] = cnt;
            }
        }

        return dp[n - 1][amount];
    }
};

// APPROACH 3: DP TABULATION WITH SPACE OPTIMIZATION
// TC: O(N.AMOUNT)
// SC: O(AMOUNT)
class Solution {
public:
    int change(int amount, vector<int>& coins) {
        int n = coins.size();
        vector<int> dp(amount + 1, 0);

        for (int i = 0; i <= amount; i += coins[0]) dp[i] = 1;

        for (int i = 1; i < n; i++) {
            vector<int> temp(amount + 1, 0);
            for (int k = 0; k <= amount; k++) {
                long long cnt = 0;
                cnt += dp[k];
                if (coins[i] <= k) cnt += temp[k - coins[i]];
                temp[k] = cnt;
            }
            dp = temp;
        }

        return dp[amount];
    }
};
