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

// APPROACH 2: RECURSION WITH MEMOIZATION WITHOUT USING SET
// TC: O(N.M)
// SC: O(N) + O(M)
class Solution {
    bool solve(int i, string &s, vector<string> &dict, vector<int> &dp) {
        if (i < 0) return true;
        
        if (dp[i] != -1) return dp[i];
        
        for (auto word: dict) {
            int len = word.length();
            int idx = i - len + 1;
            if (idx < 0) continue;
            string str = s.substr(idx, len);
            if (str == word) {
                if (solve(idx - 1, s, dict, dp)) return dp[i] = true;
            }
        }
        
        return dp[i] = false;
    }
public:
    bool wordBreak(string &s, vector<string> &dictionary) {
        int n = s.length();
        vector<int> dp(n, -1);
        return solve(n - 1, s, dictionary, dp);
    }
};

// APPROACH 3: DP TABULATION
// TC: O(N.M)
// SC: O(N)
class Solution {
public:
    bool wordBreak(string &s, vector<string> &dictionary) {
        int n = s.length();
        vector<bool> dp(n + 1, false);
        dp[0] = true;
        
        for (int i = 1; i <= n; i++) {
            for (auto word: dictionary) {
                int len = word.length();
                int idx = i - len;
                if (idx < 0) continue;
                string str = s.substr(idx, len);
                if (str == word) {
                    if (dp[idx]) dp[i] = true;
                }
            }
            
        }
        
        return dp[n];
    }
};
