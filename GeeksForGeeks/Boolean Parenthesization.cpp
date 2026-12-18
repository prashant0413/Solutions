// APPROACH 1: RECURSION WITH MEMOIZATION
// TC: O(N^3)
// SC: O(N^3) + O(N)
class Solution {
    int mod = 1e9 + 7;
private:
    int solve(int i, int j, string &s, bool isTrue, vector<vector<vector<int>>> &dp) {
        if (i > j) return 0;
        if (i == j) {
            if (isTrue) return s[i] == 'T';
            else return s[i] == 'F';
        }
        
        if (dp[i][j][isTrue] != -1) return dp[i][j][isTrue];
        
        long long ways = 0;
        for (int idx = i + 1; idx <= j - 1; idx += 2) {
            long long leftTrue = solve(i, idx - 1, s, true, dp) % mod;
            long long leftFalse = solve(i, idx - 1, s, false, dp) % mod;
            long long rightTrue = solve(idx + 1, j, s, true, dp) % mod;
            long long rightFalse = solve(idx + 1, j, s, false, dp) % mod;
            
            if (s[idx] == '&') {
                if (isTrue) ways += (leftTrue * rightTrue) % mod;
                else ways += (leftTrue * rightFalse) % mod + (leftFalse * rightTrue) % mod + (leftFalse * rightFalse) % mod;
            } else if (s[idx] == '|') {
                if (isTrue) ways += (leftTrue * rightFalse) % mod + (leftFalse * rightTrue) % mod + (leftTrue * rightTrue) % mod;
                else ways += (leftFalse * rightFalse) % mod;
            } else {
                if (isTrue) ways += (leftTrue * rightFalse) % mod + (leftFalse * rightTrue) % mod;
                else ways += (leftFalse * rightFalse) % mod + (leftTrue * rightTrue) % mod;
            }
        }
        
        return dp[i][j][isTrue] = ways % mod;
    }
public:
    int countWays(string &s) {
        int n = s.length();
        vector<vector<vector<int>>> dp(n, vector<vector<int>>(n, vector<int>(2, -1)));
        return solve(0, n - 1, s, true, dp);
    }
};
