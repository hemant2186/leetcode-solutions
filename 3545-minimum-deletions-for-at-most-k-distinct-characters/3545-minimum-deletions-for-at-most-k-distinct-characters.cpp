class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> freq(26, 0);
        for (char c : s) freq[c - 'a']++;
        sort(freq.begin(), freq.end());
        int distinct = 0;
        for (int f : freq) {
            if (f > 0) distinct++;
        }
        int deletions = 0;
        for (int f : freq) {
            if (distinct <= k) break;
            if (f > 0) {
                deletions += f;
                distinct--;
            }
        }
        return deletions;
    }
};