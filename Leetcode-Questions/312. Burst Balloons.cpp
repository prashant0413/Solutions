// APPROACH 1: RECURSION WITH MEMOIZATION
// TC: O(N^3)
// SC: O(N^2) + O(N)
class Solution {
    int solve(int i, int j, vector<int> &arr, vector<vector<int>> &dp) {
        if (i > j) return 0;
        
        if (dp[i][j] != -1) return dp[i][j];

        int maxi = INT_MIN;
        for (int idx = i; idx <= j; idx++) {
            int cost = arr[i - 1] * arr[idx] * arr[j + 1] + solve(i, idx - 1, arr, dp) + solve(idx + 1, j, arr, dp);
            maxi = max(cost, maxi);
        }
        return dp[i][j] = maxi;
    }
public:
    int maxCoins(vector<int>& nums) {
        int n = nums.size();
        nums.push_back(1);
        nums.insert(nums.begin(), 1);
        vector<vector<int>> dp(n + 2, vector<int>(n + 2, -1));
        return solve(1, n, nums, dp);
    }
};
