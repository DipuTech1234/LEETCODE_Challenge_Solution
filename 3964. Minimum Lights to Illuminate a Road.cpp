class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();

        vector<int> diff(n + 1, 0);

        // Mark coverage of existing bulbs in O(n)
        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);

                diff[l]++;
                diff[r + 1]--;
            }
        }

        vector<bool> covered(n, false);
        int active = 0;

        for (int i = 0; i < n; i++) {
            active += diff[i];
            covered[i] = (active > 0);
        }

        // Greedily install additional bulbs
        int ans = 0;
        int i = 0;

        while (i < n) {
            if (covered[i]) {
                i++;
            } else {
                ans++;

                int pos = min(i + 1, n - 1);
                int right = min(n - 1, pos + 1);

                i = right + 1;
            }
        }

        return ans;
    }
};
