class Solution {
public:
    long long gcdll(long long a, long long b) {
        return b == 0 ? a : gcdll(b, a % b);
    }

    long long lcmll(long long a, long long b) {
        return a / gcdll(a, b) * b;
    }

    long long countUgly(long long x, long long a,
                        long long b, long long c) {

        long long ab = lcmll(a, b);
        long long bc = lcmll(b, c);
        long long ac = lcmll(a, c);
        long long abc = lcmll(ab, c);

        return x / a + x / b + x / c
             - x / ab - x / bc - x / ac
             + x / abc;
    }

    int nthUglyNumber(int n, int a, int b, int c) {

        long long low = 1;
        long long high = 2e9;

        while (low < high) {
            long long mid = low + (high - low) / 2;

            if (countUgly(mid, a, b, c) >= n)
                high = mid;
            else
                low = mid + 1;
        }

        return (int)low;
    }
};