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

// APPROACH 2: DP TABULATION
// TC: O(N^2)
// SC: O(N^2)
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();

        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
        for (int i = n - 1; i >= 0; i--) {
            for (int last = i - 1; last >= -1; last--) {
                int notPick = dp[i + 1][last + 1];
                int pick = 0;
                if (last == -1 || nums[i] > nums[last]) pick = 1 + dp[i + 1][i + 1];
                dp[i][last + 1] = max(pick, notPick);
            }
        } 

        return dp[0][-1 + 1];
    }
};

// APPROACH 3: DP TABULATION WITH SPACE OPTIMIZATION
// TC: O(N^2)
// SC: O(N)
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();

        vector<int> dp(n + 1, 0);
        for (int i = n - 1; i >= 0; i--) {
            vector<int> temp(n + 1, 0);
            for (int last = i - 1; last >= -1; last--) {
                int notPick = dp[last + 1];
                int pick = 0;
                if (last == -1 || nums[i] > nums[last]) pick = 1 + dp[i + 1];
                temp[last + 1] = max(pick, notPick);
            }
            dp = temp;
        } 

        return dp[-1 + 1];
    }
};

// APPROACH 4: TABULATION OTHER METHOD
// TC: O(N^2)
// SC: O(N)
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        vector<int> dp(n, 1);

        int maxi = 1;
        for (int i = 1; i < n; i++) {
            for (int prev = 0; prev < i; prev++) {
                if (nums[prev] < nums[i]) {
                    dp[i] = max(dp[i], 1 + dp[prev]);
                }
            }
            maxi = max(dp[i], maxi);
        }

        return maxi;
    }
};

// APPROACH 5: USING BINARY SEARCH
// TC: O(N LOG N)
// SC: O(N)
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();

        vector<int> arr;
        arr.push_back(nums[0]);
        for (int i = 1; i < n; i++) {
            if (nums[i] > arr.back()) arr.push_back(nums[i]);
            else {
                int idx = lower_bound(begin(arr), end(arr), nums[i]) - begin(arr);
                arr[idx] = nums[i];
            }
        }

        return arr.size();
    }
};
