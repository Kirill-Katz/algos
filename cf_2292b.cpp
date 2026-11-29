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
    long long n, k, p;
    cin >> n >> k >> p;

    vector<int> a(n);

    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    ranges::sort(a);

    long long ans = 0;
    int i = 0;

    for (; i + k - 1 < n; i += k) {
        long long local = 0;

        for (int j = 0; j < k; ++j) {
            local += a[i + j];
        }

        ans += max(local, p);
    }

    for (; i < n; ++i) {
        ans += a[i];
    }

    cout << ans << '\n';
}
