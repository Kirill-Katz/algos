class Solution {
public:
    int minSetBits(vector<int>& nums, int k) {
        array<int, 32> cnt;
        cnt.fill(0);

        int n = (int) nums.size();
        auto cnt_to_num = [&]() -> int {
            bitset<32> bits;
            for (int i = 0; i < 32; ++i) {
                bits[i] = cnt[i] == k;
            }
            return static_cast<int>(bits.to_ulong());
        };

        auto remove_num = [&](int v) -> void {
            bitset<32> bits(v);
            for (int i = 0; i < 32; ++i) {
                if (bits[i]) cnt[i]--;
            }
        };

        auto add_num = [&](int v) -> void {
            bitset<32> bits(v);
            for (int i = 0; i < 32; ++i) {
                if (bits[i]) cnt[i]++;
            }
        };

        vector<int> target;

        for (int i = 0; i < k; ++i) {
            add_num(nums[i]);
        }
        target.push_back(cnt_to_num());

        int l = 1, r = k;
        while (l < n - k + 1) {
            remove_num(nums[l - 1]);
            add_num(nums[r]);
            target.push_back(cnt_to_num());
            l++;
            r++;
        }

        // y & xi = 0 => comp(y) & xi = xi

        int B = 17;
        int N = 1 << B;
        vector<bool> dp(N, false);

        for (auto x : target) {
            if (x == 0) return -1;
            dp[x] = true;
        }

        for (int b = 0; b < B; ++b) {
            for (int mask = 0; mask < N; ++mask) {
                if (mask & (1 << b)) {
                    dp[mask] = dp[mask] || dp[mask ^ (1 << b)];
                }
            }
        }

        int ans = INT_MAX;

        for (int y = 0; y < N; ++y) {
            int y_comp = (~y) & (N - 1);

            if (!dp[y_comp]) {
                int cnt_ans = std::popcount(static_cast<unsigned>(ans));
                int cnt_y = std::popcount(static_cast<unsigned>(y));

                if (cnt_y < cnt_ans) {
                    ans = y;
                }
            }
        }

        return ans == INT_MAX ? -1 : __builtin_popcount(ans);
    }
};
