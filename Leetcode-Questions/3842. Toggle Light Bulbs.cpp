// APPROACH 1: USING HASHING
// TC: O(N)
// SC: O(100)
class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        int hash[101] = {0};
        for (int i: bulbs) {
            hash[i]++;
        }

        vector<int> result;
        for (int i = 1; i <= 100; i++) {
            if (hash[i] & 1) result.push_back(i);
        }

        return result;
    }
};
