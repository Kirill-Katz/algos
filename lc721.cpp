class Solution {
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        unordered_map<string, int> emailToAccount;

        vector<int> parent(accounts.size());
        vector<int> size(accounts.size(), 1);
        iota(parent.begin(), parent.end(), 0);

        auto find = [&](auto&& self, int x) -> int {
            if (parent[x] != x) {
                parent[x] = self(self, parent[x]);
            }

            return parent[x];
        };

        auto union_ = [&](auto&& self, int a, int b) -> void {
            int pa = find(find, a);
            int pb = find(find, b);

            if (pa == pb) return;
            if (size[pa] < size[pb]) swap(pa, pb);

            parent[pb] = pa;
            size[pa] += size[pb];
        };

        for (int i = 0; i < (int)accounts.size(); ++i) {
            for (int j = 1; j < (int)accounts[i].size(); ++j) {
                if (emailToAccount.contains(accounts[i][j])) {
                    union_(union_, emailToAccount[accounts[i][j]], i);
                } else {
                    emailToAccount[accounts[i][j]] = i;
                }
            }
        }

        unordered_map<int, vector<string>> merged;

        for (int i = 0; i < (int)accounts.size(); ++i) {
            int p = find(find, i);
            if (p == i) {
                merged[p].push_back(accounts[p][0]);
            }
        }

        for (int i = 0; i < (int)accounts.size(); ++i) {
            int j = 0;
            int p = find(find, i);

            for (int j = 1; j < (int)accounts[i].size(); ++j) {
                if (emailToAccount[accounts[i][j]] == i) {
                    merged[p].push_back(accounts[i][j]);
                }
            }
        }

        vector<vector<string>> ans;
        for (auto& [_, m] : merged) {
            sort(m.begin() + 1, m.end());
            m.erase(unique(m.begin() + 1, m.end()), m.end());
            ans.push_back(std::move(m));
        }

        return ans;
    }
};
