#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

template <class T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

void solve();

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while (t--) solve();

    return 0;
}

void solve() {
    int n;
    cin >> n;

    long long S = 0LL;
    vector<long long> a(n);

    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        S += a[i];
    }

    map<long long, vector<int>> Rs;

    long long suffix = 0LL;
    for (int i = n - 1; i >= 2; i--) {
        suffix += a[i];
        Rs[suffix].push_back(i);
    }

    for (auto& [k, v] : Rs) {
        ranges::reverse(v);
    }

    long long L = 0LL;
    long long ans = 0LL;
    for (int i = 0; i < n - 2; ++i) {
        L += a[i];

        if (L == -1) {
            if (S == -1) {
                ans += n - i - 2;
            }
            continue;
        }

        if ((S - L) % (L + 1) != 0) {
            continue;
        }

        auto it = Rs.find((S - L) / (L + 1));

        if (it != Rs.end()) {
            auto& v = it->second;
            ans += (v.end() - upper_bound(v.begin(), v.end(), i + 1));
        }
    }

    cout << ans << '\n';
}
