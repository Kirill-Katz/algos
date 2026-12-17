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
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector<int> gaps(n - 1);

    for (int i = 0; i < n - 1; i++) {
        gaps[i] = abs(a[i] - a[i + 1]);
    }

    int max_gap = 0;
    for (int i = 0; i < n - 1; ++i) {
        max_gap = max(max_gap, abs(a[i] - a[i + 1]));
    }

    int max_cnt = 0;
    int j = 0;
    for (int i = 0; i < n - 1; ++i) {
        if (abs(a[i] - a[i + 1]) == max_gap) {
            max_cnt++;
            j = i;
        }
    }

    if (max_cnt > 2) {
        cout << max_gap << '\n';
        return;
    }

    int m = n - 1;

    vector<int> max_prefix(m + 1, 0);
    max_prefix[0] = gaps[0];
    for (int i = 1; i < m; ++i) {
        max_prefix[i] = max(max_prefix[i - 1], gaps[i]);
    }

    vector<int> max_suffix(m + 1, 0);
    max_suffix[m - 1] = gaps[m - 1];
    for (int i = m - 1; i >= 0; --i) {
        max_suffix[i] = max(gaps[i], max_suffix[i + 1]);
    }

    vector<int> seg(m * 2);
    auto fill = [&](const auto& src, auto& seg) {
        for (int i = 0; i < m; ++i) {
            seg[m + i] = src[i];
        }
        for (int i = m - 1; i > 0; --i) {
            seg[i] = max(seg[2 * i], seg[2 * i + 1]);
        }
    };

    auto change = [&](auto& seg, int p, auto v) {
        p += seg.size() / 2;
        seg[p] = v;

        while (p > 1) {
            p /= 2;
            seg[p] = max(seg[2 * p], seg[2 * p + 1]);
        }
    };

    auto get = [&](auto& seg, int l, int r) {
        int res = 0;

        for (l += m, r += m; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res = max(res, seg[l++]);
            if (r & 1) res = max(res, seg[--r]);
        }

        return res;
    };

    fill(gaps, seg);

    int ans = max_gap;
    for (int i = j; i >= 0; --i) {
        int left = i > 0 ? abs(a[i - 1] - 2 * a[j]) : 0;
        int right = abs(2 * a[i] - a[j + 1]);

        int max_outside = max(
            i >= 2 ? max_prefix[i - 2] : 0,
            max_suffix[j + 1]
        );

        ans = min(
            ans,
            max({
                left,
                right,
                2 * get(seg, i, j),
                max_outside
            }
        ));
    }

    for (int i = j + 1; i < n; ++i) {
        int left = abs(a[j] - 2 * a[i]);
        int right = i < n - 1 ? abs(a[i + 1] - 2 * a[j + 1]) : 0;

        int max_outside = max(
            j > 0 ? max_prefix[j - 1] : 0,
            i < n - 1 ? max_suffix[i + 1] : 0
        );

        ans = min(
            ans,
            max({
                left,
                right,
                2 * get(seg, j + 1, i),
                max_outside
            }
        ));
    }

    cout << ans << '\n';
}
