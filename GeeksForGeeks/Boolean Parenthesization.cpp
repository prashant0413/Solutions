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

// APPROACH 2: DP TABULATION
// TC: O(N^3)
// SC: O(N^2)
class Solution {
    int mod = 1e9 + 7;
public:
    int countWays(string &s) {
        int n = s.length();
        vector<vector<vector<int>>> dp(n + 1, vector<vector<int>>(n + 1, vector<int>(2, 0)));
        
        for (int i = 0; i < n; i++) {
            dp[i][i][0] = s[i] == 'F';
            dp[i][i][1] = s[i] == 'T';
        }
        
        for (int len = 3; len <= n; len += 2) {
            for (int i = 0; i + len <= n; i++) {
                int j = i + len - 1;
                
                long long trueWays = 0;
                long long falseWays = 0;
                for (int idx = i + 1; idx <= j - 1; idx += 2) {
                    long long leftTrue = dp[i][idx - 1][1] % mod;
                    long long leftFalse = dp[i][idx - 1][0] % mod;
                    long long rightTrue = dp[idx + 1][j][1] % mod;
                    long long rightFalse = dp[idx + 1][j][0] % mod;
                    
                    if (s[idx] == '&') {
                        trueWays += (leftTrue * rightTrue) % mod;
                        falseWays += (leftTrue * rightFalse) % mod + (leftFalse * rightTrue) % mod + (leftFalse * rightFalse) % mod;
                    } else if (s[idx] == '|') {
                        trueWays += (leftTrue * rightFalse) % mod + (leftFalse * rightTrue) % mod + (leftTrue * rightTrue) % mod;
                        falseWays += (leftFalse * rightFalse) % mod;
                    } else {
                        trueWays += (leftTrue * rightFalse) % mod + (leftFalse * rightTrue) % mod;
                        falseWays += (leftFalse * rightFalse) % mod + (leftTrue * rightTrue) % mod;
                    }
                }
                dp[i][j][0] = falseWays % mod;
                dp[i][j][1] = trueWays % mod;
            }
        } 
        
        return dp[0][n - 1][1];
    }
};
