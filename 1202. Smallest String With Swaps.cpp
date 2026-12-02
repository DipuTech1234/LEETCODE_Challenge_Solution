class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        vector<int> parent(n), rank(n, 0);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        function<int(int)> find = [&](int x) {
            if (parent[x] != x)
                parent[x] = find(parent[x]);
            return parent[x];
        };

        for (auto &p : pairs) {
            int x = find(p[0]);
            int y = find(p[1]);

            if (x != y) {
                if (rank[x] < rank[y])
                    swap(x, y);

                parent[y] = x;

                if (rank[x] == rank[y])
                    rank[x]++;
            }
        }

        unordered_map<int, vector<int>> groups;

        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(i);
        }

        for (auto &g : groups) {
            vector<int> indices = g.second;
            string chars;

            for (int idx : indices) {
                chars += s[idx];
            }

            sort(chars.begin(), chars.end());

            sort(indices.begin(), indices.end());

            for (int i = 0; i < indices.size(); i++) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};
