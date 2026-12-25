class Solution {
public:
    int flipLights(int n, int presses) {
        set<string> states;
        for (int mask = 0; mask < 16; mask++) {
            int cnt = __builtin_popcount(mask);
            if (cnt > presses || (presses - cnt) % 2 != 0) continue;
            string s = "";
            for (int i = 1; i <= min(n, 6); i++) {
                int on = 1;
                if (mask & 1) on ^= 1;
                if ((mask & 2) && i % 2 == 0) on ^= 1;
                if ((mask & 4) && i % 2 == 1) on ^= 1;
                if ((mask & 8) && (i - 1) % 3 == 0) on ^= 1;
                s += (on + '0');
            }
            states.insert(s);
        }
        return states.size();
    }
};