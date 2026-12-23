class Solution {
public:
    long long appealSum(string s) {
        long long ans = 0;
        int last[26] = {0};

        for (int i = 0; i < s.size(); i++) {
            int c = s[i] - 'a';
            ans += 1LL * (i + 1 - last[c]) * (s.size() - i);
            last[c] = i + 1;
        }

        return ans;
    }
};
