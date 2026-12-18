class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> ps(n + 1, 0), cs(n + 1, 0);
        for (int i = 0; i < n; i++) {
            ps[i + 1] = ps[i] + nums[i];
            cs[i + 1] = cs[i] + cost[i];
        }
        const long long INF = LLONG_MAX / 2;
        vector<long long> dp(n + 1, INF);
        dp[0] = 0;
        for (int i = 1; i <= n; i++) {
            for (int j = 0; j < i; j++) {
                long long curr = dp[j] + ps[i] * (cs[i] - cs[j]);
                if (j > 0) {
                    curr += 1LL * k * (cs[n] - cs[j]);
                }
                dp[i] = min(dp[i], curr);
            }
        }
        return dp[n] + 1LL * k * cs[n];
    }
};