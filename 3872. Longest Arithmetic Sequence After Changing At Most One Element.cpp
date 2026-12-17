class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> L(n, 2), R(n, 2);
        vector<long long> diff(n, 0);

        for (int i = 1; i < n; i++)
            diff[i] = (long long)nums[i] - nums[i - 1];

        // Longest arithmetic subarray ending at i
        for (int i = 2; i < n; i++) {
            if (diff[i] == diff[i - 1])
                L[i] = L[i - 1] + 1;
        }

        // Longest arithmetic subarray starting at i
        for (int i = n - 3; i >= 0; i--) {
            if (diff[i + 1] == diff[i + 2])
                R[i] = R[i + 1] + 1;
        }

        int ans = 2;

        // Without changing any element
        for (int i = 0; i < n; i++)
            ans = max(ans, L[i]);

        // Change one endpoint
        for (int i = 0; i < n - 1; i++)
            ans = max(ans, 1 + R[i + 1]);

        for (int i = 1; i < n; i++)
            ans = max(ans, 1 + L[i - 1]);

        // Change one middle element
        for (int i = 1; i < n - 1; i++) {

            long long d = (long long)nums[i + 1] - nums[i - 1];

            if (d % 2 != 0)
                continue;

            d /= 2;

            int left = 1;
            int right = 1;

            if (i >= 2 && diff[i - 1] == d)
                left = L[i - 1];

            if (i + 2 < n && diff[i + 2] == d)
                right = R[i + 1];

            ans = max(ans, left + 1 + right);
        }

        return min(ans, n);
    }
};
