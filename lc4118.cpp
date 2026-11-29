class Solution {
public:
    int minOperations(vector<int>& nums) {
        if (nums.size() <= 2) {
            return -1;
        }

        int n = (int) nums.size();
        int V = *max_element(nums.begin(), nums.end()) + n - 1;

        vector<vector<long long>> dp_left(n, vector<long long>(V + 1, LLONG_MAX));
        vector<vector<long long>> dp_right(n, vector<long long>(V + 1, LLONG_MAX));

        for (int v = 1; v <= V; ++v) {
            dp_left[0][v] = max(0, nums[0] - v);
            dp_right[n - 1][v] = max(0, nums[n - 1] - v);
        }

        for (int i = 1; i < n; ++i) {
            for (int v = i + 1; v <= V; ++v) {
                dp_left[i][v] = abs(nums[i] - v) + dp_left[i - 1][v - 1];
                dp_left[i][v] = min(dp_left[i][v], dp_left[i][v - 1]);
            }
        }

        for (int i = n - 2; i >= 0; --i) {
            for (int v = n - i; v <= V; ++v) {
                dp_right[i][v] = abs(nums[i] - v) + dp_right[i + 1][v - 1];
                dp_right[i][v] = min(dp_right[i][v], dp_right[i][v - 1]);
            }
        }

        long long ans = LLONG_MAX;
        for (int i = 1; i < n - 1; ++i) {
            long long local = LLONG_MAX;

            long long start = max(i + 1, n - i);

            for (int v = start; v <= V; ++v) {
                local = min(local, abs(nums[i] - v) + dp_left[i - 1][v - 1] + dp_right[i + 1][v - 1]);
            }

            ans = min(ans, local);
        }

        return ans;
    }
};
