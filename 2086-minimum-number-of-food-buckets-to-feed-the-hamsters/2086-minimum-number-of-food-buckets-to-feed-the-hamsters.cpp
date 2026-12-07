class Solution {
public:
    int minimumBuckets(string h) {
        int n = h.size();
        int ans = 0;

        for (int i = 0; i < n; i++) {
            if (h[i] != 'H') continue;

            if (i > 0 && h[i - 1] == 'B') continue;

            if (i + 1 < n && h[i + 1] == '.') {
                h[i + 1] = 'B';
                ans++;
            } 
            else if (i > 0 && h[i - 1] == '.') {
                h[i - 1] = 'B';
                ans++;
            } 
            else {
                return -1;
            }
        }

        return ans;
    }
};