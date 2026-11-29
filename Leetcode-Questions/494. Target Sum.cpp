// APPROACH 1: RECURSION
// TC: O(2^N)
// SC: O(N)
class Solution {
    int solve(int i, vector<int> &nums, int target, int sum) {
        if (i == 0) {
            int plus = sum + nums[i];
            int minus = sum - nums[i];
            int cnt = 0;
            if (plus == target) cnt++;
            if (minus == target) cnt++;
            return cnt;
        }

        int cnt = 0;
        cnt += solve(i - 1, nums, target, sum + nums[i]);
        cnt += solve(i - 1, nums, target, sum - nums[i]);

        return cnt;
    }
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();
        return solve(n - 1, nums, target, 0);
    }
};

// APPROACH 2: RECURSION WITH MEMOIZATION
// TC: O(N.TARGET)
// SC: O(N.TARGET) + O(N)
class Solution {
    int solve(int i, vector<int> &nums, int target, vector<unordered_map<int, int>> &dp) {
        if (i == 0) {
            int plus = target + nums[i];
            int minus = target - nums[i];
            int cnt = 0;
            if (0 == plus) cnt++;
            if (0 == minus) cnt++;
            return cnt;
        }

        if (target)
        if (dp[i].count(target)) return dp[i][target];

        int cnt = 0;
        cnt += solve(i - 1, nums, target + nums[i], dp);
        cnt += solve(i - 1, nums, target - nums[i], dp);

        return dp[i][target] = cnt;
    }
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();
        vector<unordered_map<int, int>> dp(n);
        return solve(n - 1, nums, target, dp);
    }
};
