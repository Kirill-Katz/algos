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

    array<int, 32> cnts;
    cnts.fill(0);

    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < 32; ++j) {
            cnts[j] += (i >> j) & 1;
        }
    }

    set<int> change;
    int h = -1;
    for (int j = 31; j >= 0; --j) {
        if (cnts[j] != 0) {
            cnts[j]--;
            cnts[j + 1]++;
            change.insert((1 << j));
            h = j;
            break;
        }
    }

    for (int i = h; i > 0;) {
        if (cnts[i] % 2) {
            i--;
            continue;
        }

        int j = i - 1;
        while (j != 0 && cnts[j] % 2) {
            j--;
        }

        int k = j;
        while (k != i) {
            change.insert((1 << k));
            k++;
        }

        i = j - 1;
    }

    for (int i = 1; i <= n; ++i) {
        cout << (change.contains(i) ? "1" : "0") << ' ';
    }

    cout << '\n';
}
