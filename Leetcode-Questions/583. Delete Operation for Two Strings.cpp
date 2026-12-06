// APPROACH 1: USING LONGEST COMMON SUBSEQUENCE TECHNIQUE
// TC: O(N.M)
// SC: O(M)
class Solution {
    int lcs(string &s1, string &s2) {
        int n = s1.length();
        int m = s2.length();

        vector<int> dp(m + 1, 0);
        for (int i = 1; i <= n; i++) {
            vector<int> temp(m + 1, 0);
            for (int j = 1; j <= m; j++) {
                if (s1[i - 1] == s2[j - 1]) temp[j] = dp[j - 1] + 1;
                else temp[j] = max(dp[j], temp[j - 1]);
            }
            dp = temp;
        }

        return dp[m];
    }
public:
    int minDistance(string word1, string word2) {
        int n = word1.length();
        int m = word2.length();
        int common = lcs(word1, word2);
        return m + n - 2 * common;
    }
};
