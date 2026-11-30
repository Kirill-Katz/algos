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
    int n, k;
    cin >> n >> k;

    vector<int> a(n);

    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // a_j as the ith element => i - 1 before and k - i after
    // => j - 1 >= i - 1 and n - j >= k - i
    // => j >= i and j <= n - k + i
    // => i <= j <= n - k + i
    //

    int len = n - k + 1;
    int run = 0;
    int ans = 0;

    for (int i = 0; i < n; ++i) {
        if (i > 0 && a[i] == a[i - 1]) {
            ++run;
        } else {
            run = 1;
        }

        if (run >= len) {
            ans++;
        }
    }

    cout << ans << '\n';
}
