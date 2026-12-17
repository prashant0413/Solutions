// APPROACH 2: DP TABULATION
// TC: O(N^2)
// SC: O(N^2)
class Solution {
public:
    int minCost(int n, vector<int>& cuts) {
        int c = cuts.size();
        cuts.insert(begin(cuts), 0);
        cuts.push_back(n);
        sort(begin(cuts), end(cuts));
        vector<vector<int>> dp(c + 2, vector<int>(c + 2, 0));

        for (int i = c; i >= 1; i--) {
            for (int j = 1; j <= c; j++) {
                if (i > j) continue;

                int minCost = INT_MAX;
                for (int idx = i; idx <= j; idx++) {
                    int cost = cuts[j + 1] - cuts[i - 1] + dp[i][idx - 1] + dp[idx + 1][j];
                    minCost = min(cost, minCost); 
                }

                dp[i][j] = minCost;
            } 
        }

        return dp[1][c];
    }
};
