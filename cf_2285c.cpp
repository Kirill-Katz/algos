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

constexpr long long mod = 1e9 + 7;

long long exp(long long a, long long b) {
    long long res = 1LL;
    long long temp = a % mod;

    while (b > 0) {
        if (b & 1) {
            res = res * temp % mod;
        }

        temp = (temp * temp) % mod;
        b >>= 1;
    }

    return res;
}

void solve() {
    int n;
    cin >> n;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    ranges::sort(a, greater<>());
    for (int i = 0; i < n - 1; ++i) {
        if (a[i] == a[i + 1]) {
            a.erase(a.begin() + i, a.end());
            break;
        }
    }

    long long ans = 1;

    for (int i = 0; i < (int)a.size(); ++i) {
        ans = (ans + exp((a[i] - 1), (i + 1))) % mod;
    }

    cout << ans << '\n';
    // assume mx is the maximum and k is the next smallest number,
    // we get +1 for all the numbers [mx, k].
    //
    // if there exists a value a[i] such that it appears more than twice then all the numbers
    // initially below this a[i] cannot be changed.
    //
    // if we pick a number < k then in the next move we can pick any number [1, k),
    // so if we pick a number < k we get (k - 1) * (k - 1). Can we do induction?
    //
    //
    //

}
