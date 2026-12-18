class Solution {
public:
    using ll = long long;

    struct Line {
        ll m, b;

        ll query(ll x) {
            return m * x + b;
        }
    };

    bool bad(Line a, Line b, Line c) {
        return (__int128)(b.b - a.b) * (b.m - c.m) >=
               (__int128)(c.b - b.b) * (a.m - b.m);
    }

    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<ll> preNum(n + 1, 0);
        vector<ll> preCost(n + 1, 0);

        for (int i = 1; i <= n; i++) {
            preNum[i] = preNum[i - 1] + nums[i - 1];
            preCost[i] = preCost[i - 1] + cost[i - 1];
        }

        const ll INF = LLONG_MAX / 4;

        vector<ll> prev(n + 1, INF);
        vector<ll> curr(n + 1, INF);

        prev[0] = 0;

        ll answer = INF;

        for (int j = 1; j <= n; j++) {
            deque<Line> dq;

            curr.assign(n + 1, INF);

            auto addLine = [&](ll m, ll b) {
                Line nw = {m, b};

                while (dq.size() >= 2 &&
                       bad(dq[dq.size() - 2], dq.back(), nw)) {
                    dq.pop_back();
                }

                dq.push_back(nw);
            };

            for (int i = j; i <= n; i++) {

                int l = i - 1;

                if (prev[l] != INF) {
                    addLine(-preCost[l], prev[l]);
                }

                ll x = preNum[i] + 1LL * k * j;

                while (dq.size() >= 2 &&
                       dq[0].query(x) >= dq[1].query(x)) {
                    dq.pop_front();
                }

                if (!dq.empty()) {
                    curr[i] = x * preCost[i] + dq.front().query(x);
                }
            }

            answer = min(answer, curr[n]);
            prev.swap(curr);
        }

        return answer;
    }
};
