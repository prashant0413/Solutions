// APPROACH 1: USING LONGEST INCREASING SEQUENCE
// TC: O(N^2)
// SC: O(2N)
class Solution {
public:
    int findNumberOfLIS(vector<int>& arr) {
        int n = arr.size();

        int maxi = 1;
        vector<int> dp(n, 1);
        vector<int> cnt(n, 1);
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (arr[j] < arr[i] && dp[j] + 1 > dp[i]) {
                    dp[i] = dp[j] + 1;
                    cnt[i] = cnt[j];
                } else if (arr[j] < arr[i] && dp[j] + 1 == dp[i]) {
                    cnt[i] += cnt[j];
                }
            }
            maxi = max(dp[i], maxi);
        }

        int totalCnt = 0;
        for (int i = 0; i < n; i++) {
            totalCnt += (dp[i] == maxi) ? cnt[i] : 0;
        }

        return totalCnt;
    }
};
