
class Solution {
public:
    using ll = long long;

    struct Line {
        ll m, b;

        ll get(ll x) {
            return m * x + b;
        }
    };

    bool bad(Line a, Line b, Line c) {
        return (__int128)(b.b - a.b) * (b.m - c.m)
             >= (__int128)(c.b - b.b) * (a.m - b.m);
    }

    long long minimumCost(vector<int>& nums,
                          vector<int>& cost, int k) {
        int n = nums.size();

        vector<ll> p(n + 1, 0), c(n + 1, 0);

        for (int i = 1; i <= n; i++) {
            p[i] = p[i - 1] + nums[i - 1];
            c[i] = c[i - 1] + cost[i - 1];
        }

        const ll INF = LLONG_MAX / 4;

        vector<ll> prev(n + 1, INF);
        vector<ll> curr(n + 1, INF);

        prev[0] = 0;

        ll ans = INF;

        for (int groups = 1; groups <= n; groups++) {
            fill(curr.begin(), curr.end(), INF);

            deque<Line> dq;

            for (int i = 1; i <= n; i++) {

                int j = i - 1;

                if (prev[j] != INF) {
                    Line nw = {
                        -c[j],
                        prev[j] - 1LL * k * c[j]
                    };

                    while (dq.size() >= 2 &&
                           bad(dq[dq.size()-2],
                               dq.back(), nw)) {
                        dq.pop_back();
                    }

                    dq.push_back(nw);
                }

                while (dq.size() >= 2 &&
                       dq[0].get(p[i]) >=
                       dq[1].get(p[i])) {
                    dq.pop_front();
                }

                if (!dq.empty()) {
                    curr[i] =
                        p[i] * c[i] + dq.front().get(p[i]);
                }
            }

            if (curr[n] != INF) {
                ans = min(ans,
                    curr[n] + 1LL * k * groups * c[n]);
            }

            prev.swap(curr);
        }

        return ans;
    }
};
