// APPROACH 1: RECURSION WITH MEMOIZATION
// TC: O(N^2)
// SC: O(N^2) + O(N)
class Solution {
    int solve(int i, vector<int> &nums, int last, vector<vector<int>> &dp) {
        if (i == 0) {
            if (last == -1 || nums[i] < nums[last]) return 1;
            return 0;
        }

        if (last != -1 && dp[i][last] != -1) return dp[i][last];

        int notPick = solve(i - 1, nums, last, dp);
        int pick = 0;
        if (last == -1 || nums[i] < nums[last]) pick = 1 + solve(i - 1, nums, i, dp);

        return (last != -1) ? dp[i][last] = max(pick, notPick) : max(pick, notPick);
    }
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> dp(n, vector<int>(n, -1));
        return solve(n - 1, nums, -1, dp);
    }
};
