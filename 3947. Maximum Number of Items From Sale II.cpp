class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        int maxF = 0;
        int minP = INT_MAX;

        vector<int> freq(n + 1, 0);

        for (auto& item : items) {
            int f = item[0];
            int p = item[1];

            freq[f]++;
            maxF = max(maxF, f);
            minP = min(minP, p);
        }

        // Count how many items have factors divisible by each factor.
        vector<int> cnt(maxF + 1, 0);

        for (int i = 1; i <= maxF; i++) {
            for (int j = i; j <= maxF; j += i) {
                cnt[i] += freq[j];
            }
        }

        // Cheapest items first.
        sort(items.begin(), items.end(),
             [](const vector<int>& a, const vector<int>& b) {
                 return a[1] < b[1];
             });

        long long ans = 0;
        long long rem = budget;

        // Buy value-2 copies whenever cheaper than two
        // copies of the globally cheapest item.
        for (auto& item : items) {
            int factor = item[0];
            int price = item[1];

            if (2LL * price >= 2LL * minP * 2) {
                break;
            }

            int gain = cnt[factor] - 1;

            if (gain <= 0) {
                continue;
            }

            long long take = min((long long)gain, rem / price);

            ans += 2LL * take;
            rem -= take * price;
        }

        // Spend remaining budget on cheapest single-value copies.
        ans += rem / minP;

        return (int)ans;
    }
};
