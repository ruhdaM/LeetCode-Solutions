class Solution {
public:
    vector<int> topoSort(vector<vector<int>>& adj, vector<int>& indegree,
                         int n) {
        queue<int> q;
        vector<int> order;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            order.push_back(node);

            for (auto next : adj[node]) {
                indegree[next]--;

                if (indegree[next] == 0)
                    q.push(next);
            }
        }

        if (order.size() != n)
            return {};

        return order;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign unique groups to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        // Item graph and group graph
        vector<vector<int>> itemAdj(n);
        vector<vector<int>> groupAdj(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Build both graphs
        for (int i = 0; i < n; i++) {
            for (auto prev : beforeItems[i]) {

                itemAdj[prev].push_back(i);
                itemIndegree[i]++;

                if (group[prev] != group[i]) {
                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sorting
        vector<int> itemOrder = topoSort(itemAdj, itemIndegree, n);

        vector<int> groupOrder = topoSort(groupAdj, groupIndegree, m);

        // Check for cycles
        if (itemOrder.size() != n || groupOrder.size() != m)
            return {};

        // Store sorted items in their respective groups
        vector<vector<int>> groupedItems(m);

        for (auto item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        // Construct final answer
        vector<int> ans;

        for (auto g : groupOrder) {
            for (auto item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};