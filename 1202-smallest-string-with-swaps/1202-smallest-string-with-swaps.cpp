class DSU {
public:
    vector<int> parent, rank_;

    DSU(int n) {
        parent.resize(n);
        rank_.resize(n, 0);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int x, int y) {
        int px = find(x);
        int py = find(y);

        if (px == py)
            return;

        if (rank_[px] < rank_[py]) {
            parent[px] = py;
        }
        else if (rank_[px] > rank_[py]) {
            parent[py] = px;
        }
        else {
            parent[py] = px;
            rank_[px]++;
        }
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        DSU dsu(n);

        for (auto &p : pairs) {
            dsu.unite(p[0], p[1]);
        }

        unordered_map<int, vector<int>> groups;

        for (int i = 0; i < n; i++) {
            groups[dsu.find(i)].push_back(i);
        }

        string ans = s;

        for (auto &it : groups) {
            vector<int> &idx = it.second;

            string chars = "";

            for (int i : idx) {
                chars.push_back(s[i]);
            }

            sort(idx.begin(), idx.end());
            sort(chars.begin(), chars.end());

            for (int i = 0; i < idx.size(); i++) {
                ans[idx[i]] = chars[i];
            }
        }

        return ans;
    }
};