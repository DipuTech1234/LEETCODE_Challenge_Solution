class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long max1 = LLONG_MIN, max2 = LLONG_MIN;
        long long min1 = LLONG_MAX, min2 = LLONG_MAX;

        for (int x : nums) {
            if (x > max1) {
                max2 = max1;
                max1 = x;
            } else if (x > max2) {
                max2 = x;
            }

            if (x < min1) {
                min2 = min1;
                min1 = x;
            } else if (x < min2) {
                min2 = x;
            }
        }

        long long ans = 0;
        long long x = 100000;

        ans = max(ans, x * max1 * max2);
        ans = max(ans, -x * min1 * max1);
        ans = max(ans, x * min1 * min2);
        ans = max(ans, -x * max1 * max2);

        return ans;
    }
};
