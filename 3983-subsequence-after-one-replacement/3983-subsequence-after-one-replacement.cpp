class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        vector<int> pref(n, -1), suff(n + 1, -1);
        suff[n] = m;
        int j = 0;
        for (int i = 0; i < m && j < n; i++) {
            if (t[i] == s[j]) {
                pref[j] = i;
                j++;
            }
        }
        if (j == n) return true;
        j = n - 1;
        for (int i = m - 1; i >= 0 && j >= 0; i--) {
            if (t[i] == s[j]) {
                suff[j] = i;
                j--;
            }
        }
        for (int i = 0; i < n; i++) {
            int left = (i == 0) ? -1 : pref[i - 1];
            int right = suff[i + 1];
            if (left != -1 || i == 0) {
                if (right != -1 && left + 1 < right) {
                    return true;
                }
            }
        }
        return false;
    }
};