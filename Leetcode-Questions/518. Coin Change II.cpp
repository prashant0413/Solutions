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
