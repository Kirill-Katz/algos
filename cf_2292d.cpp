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

    vector<int> x(n);
    vector<int> y(n);

    for (int i = 0; i < n; ++i) {
        cin >> x[i];
    }

    for (int i = 0; i < n; ++i) {
        cin >> y[i];
    }

    vector<int> d(n);
    for (int i = 0; i < n; ++i) {
        d[i] = x[i] - y[i];
    }

    vector<vector<long long>> dp(2, vector<long long>(n));

    dp[0][n - 1] = d[n - 1];
    dp[1][n - 1] = 0;

    for (int i = n - 2; i >= 0; --i) {
        dp[0][i] = d[i] + max(dp[1][i + 1], dp[0][i + 1]);
        dp[1][i] = -1LL * max(dp[1][i + 1], dp[0][i + 1]);
    }

    long long ans = max(dp[1][0], dp[0][0]);
    if (ans > 0) {
        cout << "Sunny" << '\n';
    } else if (ans == 0) {
        cout << "Draw" << '\n';
    } else {
        cout << "Aubrey" << '\n';
    }

}
