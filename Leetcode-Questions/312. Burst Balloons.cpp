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

// APPROACH 2: DP TABULATION
// TC: O(N^3)
// SC: O(N^2)
class Solution {
public:
    int maxCoins(vector<int>& nums) {
        int n = nums.size();
        nums.push_back(1);
        nums.insert(nums.begin(), 1);
        vector<vector<int>> dp(n + 2, vector<int>(n + 2, 0));

        for (int i = n; i >= 1; i--) {
            for (int j = 1; j <= n; j++) {
                if (i > j) continue;
                long long maxi = INT_MIN;
                for (int idx = i; idx <= j; idx++) {
                    long long cost = 1LL * nums[i - 1] * nums[idx] * nums[j + 1] + dp[i][idx - 1] + dp[idx + 1][j];
                    maxi = max(cost, maxi);
                }
                dp[i][j] = maxi;
            }
        }

        return dp[1][n];
    }
};
