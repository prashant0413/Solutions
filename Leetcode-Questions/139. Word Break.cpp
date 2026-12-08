// APPROACH 1: RECURSION WITH MEMOIZATION
// TC: O(N.M)
// SC: O(N) + O(M)
class Solution {
    bool solve(int i, string &s, unordered_set<string> &mpp, vector<int> &dp) {
        if (i < 0) return true;
        
        if (dp[i] != -1) return dp[i];
        
        for (int k = i; k >= 0; k--) {
            string word = s.substr(k, i - k + 1);
            if (mpp.count(word)) {
                if (solve(k - 1, s, mpp, dp)) return dp[i] = true;
            }
        }
        
        return dp[i] = false;
    }
  public:
    bool wordBreak(string &s, vector<string> &dictionary) {
        int n = s.length();
        unordered_set<string> mpp;
        for (auto it: dictionary) mpp.insert(it);
        
        vector<int> dp(n, -1);
        return solve(n - 1, s, mpp, dp);
    }
};
