class Solution {
    class DSU {
    public:
        vector<int> parent;
        vector<vector<int>> restrictions;
        int n;
        DSU(int n, vector<vector<int>>& res) : n(n), restrictions(res) {
            parent.reserve(n);
            for (int i = 0; i < n; i++)
                parent.push_back(i);
        }
        int find(int x) {
            if (parent[x] == x)
                return x;
            return parent[x] = find(parent[x]);
        }
        bool merge(int x, int y) {
            x = find(x), y = find(y);
            if (x == y)
                return 1;

            // now check restrictions
            for (auto& res : restrictions) {
                int u = find(res[0]), v = find(res[1]);
                if ((u == x && v == y) || (u == y && v == x)) {
                    return false;
                }
            }
            // survived

            parent[y] = x;
            return true;
        }
    };

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        vector<bool> response;
        DSU dsu(n, restrictions);
        for (auto& req : requests) {
            response.push_back(dsu.merge(req[0], req[1]));
        }

        return response;
    }
};