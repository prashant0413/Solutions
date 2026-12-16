// APPROACH 1: RECURSION WITH MEMOIZATION
// TC: O(N^2)
// SC: O(N) + O(N)
class Solution {
    bool isPalindrome(string &temp) {
        int l = 0;
        int r = temp.length() - 1;
        while (l < r) {
            if (temp[l] != temp[r]) return false;
            l++; r--;
        }

        return true;
    }

    int solve(int i, string &s, int n, vector<int> &dp) {
        if (i >= n) return 0;
        string str = s.substr(i);
        if (isPalindrome(str)) return 0;

        if (dp[i] != -1) return dp[i];

        string temp = "";
        int minCost = INT_MAX;
        for (int idx = i; idx < n; idx++) {
            temp += s[idx];
            if (isPalindrome(temp)) {
                int cost = 1 + solve(idx + 1, s, n, dp);
                minCost = min(cost, minCost);
            }
        }

        return dp[i] = minCost;
    }
public:
    int minCut(string s) {
        int n = s.length();
        vector<int> dp(n, -1);
        return solve(0, s, n, dp);
    }
};
