class Solution {
public:
    vector<int> topoSort(
        int n,
        vector<vector<int>>& graph,
        vector<int>& indegree
    ) {
        queue<int> q;
        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0)
                q.push(i);
        }
        vector<int> order;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (int v : graph[u]) {
                indegree[v]--;
                if (indegree[v] == 0)
                    q.push(v);
            }
        }
        if (order.size() != n)
            return {};
        return order;
    }
    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);
        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;
                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }
        vector<int> itemOrder =
            topoSort(n, itemGraph, itemIndegree);
        if (itemOrder.empty())
            return {};
        vector<int> groupOrder =
            topoSort(m, groupGraph, groupIndegree);
        if (groupOrder.empty())
            return {};
        vector<vector<int>> itemsInGroup(m);
        for (int item : itemOrder) {
            itemsInGroup[group[item]].push_back(item);
        }
        vector<int> ans;
        for (int g : groupOrder) {
            for (int item : itemsInGroup[g]) {
                ans.push_back(item);
            }
        }
        return ans;
    }
};