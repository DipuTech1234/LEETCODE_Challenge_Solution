class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        parent.resize(n);
        sz.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);

        vector<bool> result;

        for (auto &req : requests) {
            int u = find(req[0]);
            int v = find(req[1]);

            bool valid = true;

            for (auto &r : restrictions) {
                int x = find(r[0]);
                int y = find(r[1]);

                if ((x == u && y == v) || (x == v && y == u)) {
                    valid = false;
                    break;
                }
            }

            result.push_back(valid);

            if (valid)
                unite(u, v);
        }

        return result;
    }
};
