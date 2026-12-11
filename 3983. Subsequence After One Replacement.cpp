class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();

        if (n > m) return false;

        vector<array<int, 26>> nxt(m + 1);

        nxt[m].fill(m);

        for (int i = m - 1; i >= 0; i--) {
            nxt[i] = nxt[i + 1];
            nxt[i][t[i] - 'a'] = i;
        }

        int dp0 = 0, dp1 = m + 1;

        for (char c : s) {
            int ndp0 = m + 1;
            int ndp1 = m + 1;

            if (dp0 < m) {
                int pos = nxt[dp0][c - 'a'];
                if (pos < m)
                    ndp0 = pos + 1;

                ndp1 = dp0 + 1;
            }

            if (dp1 < m) {
                int pos = nxt[dp1][c - 'a'];
                if (pos < m)
                    ndp1 = min(ndp1, pos + 1);
            }

            dp0 = ndp0;
            dp1 = ndp1;
        }

        return dp1 <= m;
    }
};
