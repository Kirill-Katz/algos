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
    string s;

    cin >> n >> s;

    if (n % 2) {
        cout << "no" << '\n';
        return;
    }

    bool ans = false;
    for (int i = 1; i < n; ++i) {
        if (s[i] == s[i - 1]) {
            ans = true;
        }
    }

    cout << (ans ? "YES" : "NO") << '\n';

}
