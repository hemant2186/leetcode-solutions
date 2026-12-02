class Solution {
public:
    long long lcm(long long x, long long y) {
        return (x / gcd(x, y)) * y;
    }
    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = lcm(a, b);
        long long bc = lcm(b, c);
        long long ac = lcm(a, c);
        long long abc = lcm(ab, c);
        auto count = [&](long long x) -> long long {
            return x / a + x / b + x / c
                 - x / ab - x / bc - x / ac
                 + x / abc;
        };

        long long low = 1, high = 2e9;
        while (low < high) {
            long long mid = low + (high - low) / 2;
            if (count(mid) >= n) high = mid;
            else low = mid + 1;
        }
        return (int)low;
    }
};