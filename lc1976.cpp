class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        vector<vector<pair<int,long long>>> g(n);
        vector<long long> dist(n, LLONG_MAX);
        constexpr long long mod = 1e9 + 7;

        for (const auto& r : roads) {
            int u = r[0];
            int v = r[1];
            long long t = r[2];

            g[u].push_back({ t, v });
            g[v].push_back({ t, u });
        }

        priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
        vector<long long> ways(n, 0);

        pq.push({ 0, 0 });
        dist[0] = 0;
        ways[0] = 1;

        while (!pq.empty()) {
            auto [d, v] = pq.top();
            pq.pop();

            if (dist[v] < d) {
                continue;
            }

            for (auto [w, u] : g[v]) {
                long long nd = 1LL * w + d;

                if (dist[u] > nd) {
                    pq.push({ dist[v] + w, u });
                    dist[u] = dist[v] + w;
                    ways[u] = ways[v];
                } else if (nd == dist[u]) {
                    ways[u] = (ways[u] + ways[v]) % mod;
                }
            }
        }

        return ways[n - 1];
    }
};
