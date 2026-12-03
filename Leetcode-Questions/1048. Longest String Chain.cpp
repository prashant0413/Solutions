// APPROACH 1: USING LONGEST INCREASING SUBSEQUENCE CONCEPT
// TC: O(N^2.L)
// SC: O(N)
class Solution {
    bool check(string &s1, string &s2) {
        if (s1.size() - 1 != s2.size()) return false;

        int first = 0;
        int second = 0;
        while (first < s1.size()) {
            if (s1[first] == s2[second]) {
                first++;
                second++;
            } else {
                first++;
            }
        }

        return first == s1.size() && second == s2.size();
    }
public:
    int longestStrChain(vector<string>& words) {
        int n = words.size();

        auto cmp = [](string &s1, string &s2) {
            return s1.size() < s2.size();
        };
        sort(begin(words), end(words), cmp);

        int maxi = 1;
        vector<int> dp(n, 1);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (check(words[i], words[j]) && dp[j] + 1 > dp[i]) {
                    dp[i] = dp[j] + 1;
                }
            }
            if (dp[i] > maxi) maxi = dp[i];
        }

        return maxi;
    }
};
