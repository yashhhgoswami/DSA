class Solution {
public:
    vector<int> topo(int cnt, vector<vector<int>>& adj, vector<int>& indeg) {
        vector<int> order;
        queue<int> q;
        for (int i = 0; i < cnt; i++) if (indeg[i] == 0) q.push(i);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);
            for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
        }
        return (int)order.size() == cnt ? order : vector<int>();
    }

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        vector<int> gid(n);
        int G = m;
        for (int i = 0; i < n; i++) gid[i] = (group[i] == -1) ? G++ : group[i];

        vector<vector<int>> itemAdj(n), groupAdj(G);
        vector<int> itemIn(n, 0), groupIn(G, 0);

        for (int i = 0; i < n; i++) {
            for (int b : beforeItems[i]) {
                itemAdj[b].push_back(i);
                itemIn[i]++;
                if (gid[b] != gid[i]) {
                    groupAdj[gid[b]].push_back(gid[i]);
                    groupIn[gid[i]]++;
                }
            }
        }

        vector<int> itemOrder = topo(n, itemAdj, itemIn);
        if (itemOrder.empty()) return {};
        vector<int> groupOrder = topo(G, groupAdj, groupIn);
        if (groupOrder.empty()) return {};

        vector<vector<int>> members(G);
        for (int it : itemOrder) members[gid[it]].push_back(it);

        vector<int> result;
        result.reserve(n);
        for (int g : groupOrder)
            for (int it : members[g]) result.push_back(it);
        return result;
    }
};