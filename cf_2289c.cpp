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

    vector<int> a(n);
    vector<pair<int,int>> pos(n);

    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        pos[i] = { a[i], i };
    }

    ranges::sort(pos);

    set<int> seen;
    long long ans = 0;

    for (int i = 0; i < n; ++i) {
        auto [v, idx] = pos[i];

        auto it = seen.lower_bound(idx);
        int left_bound = -1;

        if (it != seen.begin()) {
            --it;
            left_bound = *it;
        }

        auto it2 = seen.lower_bound(idx);
        int right_bound = n;

        if (it2 != seen.end()) {
            right_bound = *it2;
        }

        seen.insert(idx);
        if (right_bound != idx + 1 && left_bound != idx - 1) {
            ans += 2;
        } else {
            ans += right_bound - left_bound - 1;
        }
    }

    cout << ans << '\n';
}
