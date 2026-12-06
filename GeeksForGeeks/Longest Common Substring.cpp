// APPROACH 1: USING LONGEST COMMON SUBSEQUENCE TECHNIQUE
// TC: O(N.M)
// SC: O(N.M)
class Solution {
  public:
    int longCommSubstr(string& s1, string& s2) {
        int n = s1.size();
        int m = s2.size();
        
        int maxi = 0;
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (s1[i - 1] == s2[j - 1]) {
                    dp[i][j] = 1 + dp[i - 1][j - 1];
                    maxi = max(maxi, dp[i][j]);
                } else {
                    dp[i][j] = 0;
                }
            }
        }
        
        return maxi;
    }
};

// APPROACH 2: USING LONGEST COMMON SUBSEQUENCE TECHNIQUE WITH SPACE OPTIMIZATION
// TC: O(N.M)
// SC: O(M)
class Solution {
  public:
    int longCommSubstr(string& s1, string& s2) {
        int n = s1.size();
        int m = s2.size();
        
        int maxi = 0;
        vector<int> dp(m + 1, 0);
        for (int i = 1; i <= n; i++) {
            vector<int> temp(m + 1, 0);
            for (int j = 1; j <= m; j++) {
                if (s1[i - 1] == s2[j - 1]) {
                    temp[j] = 1 + dp[j - 1];
                    maxi = max(maxi, temp[j]);
                } else {
                    temp[j] = 0;
                }
            }
            dp = temp;
        }
        
        return maxi;
    }
};
