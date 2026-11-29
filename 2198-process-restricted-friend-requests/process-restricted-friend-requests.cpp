
class Solution {
public:
    vector<int> parent, size;

    int findUPar(int node) {
        if (parent[node] == node)
            return node;

        return parent[node] = findUPar(parent[node]);
    }

    void unionBySize(int u, int v) {
        int pu = findUPar(u);
        int pv = findUPar(v);

        if (pu == pv)
            return;

        if (size[pu] < size[pv]) {
            parent[pu] = pv;
            size[pv] += size[pu];
        } else {
            parent[pv] = pu;
            size[pu] += size[pv];
        }
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {

        parent.resize(n);
        size.resize(n, 1);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        vector<bool> ans;

        for (auto& req : requests) {
            int pu = findUPar(req[0]);
            int pv = findUPar(req[1]);

            bool valid = true;

            if (pu != pv) {
                for (auto& res : restrictions) {
                    int px = findUPar(res[0]);
                    int py = findUPar(res[1]);

                    if ((px == pu && py == pv) || (px == pv && py == pu)) {
                        valid = false;
                        break;
                    }
                }
            }

            if (valid)
                unionBySize(pu, pv);

            ans.push_back(valid);
        }

        return ans;
    }
};
