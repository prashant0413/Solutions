// APPROACH 1: USING LONGEST INCREASING SUBSEQUENCE CONCEPT
// TC: O(N^2)
// SC: O(2N)
class Solution {
public:
    vector<int> largestDivisibleSubset(vector<int>& arr) {
        int n = arr.size();
        int lastIdx = 0;
        int maxi = 1;
        sort(begin(arr), end(arr));
        vector<int> dp(n, 1), hash(n);

        for (int i = 0; i < n; i++) {
            hash[i] = i;
            for (int j = 0; j < i; j++) {
                if (arr[i] % arr[j] == 0 && 1 + dp[j] > dp[i]) {
                    dp[i] = 1 + dp[j];
                    hash[i] = j;
                }
            }
            if (dp[i] > maxi) {
                lastIdx = i;
                maxi = dp[i];
            }
        }

        vector<int> ans;
        ans.push_back(arr[lastIdx]);
        while (hash[lastIdx] != lastIdx) {
            lastIdx = hash[lastIdx];
            ans.push_back(arr[lastIdx]);
        }
        
        return ans;
    }
};
