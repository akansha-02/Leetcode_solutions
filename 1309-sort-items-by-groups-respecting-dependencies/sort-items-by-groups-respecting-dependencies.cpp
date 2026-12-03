
class Solution {
public:

    vector<int> topoSort(vector<vector<int>>& adj,
                         vector<int>& indegree) {

        queue<int> q;
        vector<int> ans;

        for(int i = 0; i < indegree.size(); i++) {
            if(indegree[i] == 0)
                q.push(i);
        }

        while(!q.empty()) {
            int node = q.front();
            q.pop();

            ans.push_back(node);

            for(int nei : adj[node]) {
                indegree[nei]--;

                if(indegree[nei] == 0)
                    q.push(nei);
            }
        }

        return ans;
    }

    vector<int> sortItems(int n, int m,
                          vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign unique groups to ungrouped items
        for(int i = 0; i < n; i++) {
            if(group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Build both graphs
        for(int i = 0; i < n; i++) {

            for(int prev : beforeItems[i]) {

                if(group[prev] == group[i]) {
                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;
                }
                else {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort on groups
        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree);

        if(groupOrder.size() != m)
            return {};

        // Topological sort on items
        vector<int> itemOrder =
            topoSort(itemGraph, itemIndegree);

        if(itemOrder.size() != n)
            return {};

        // Store sorted items group-wise
        vector<vector<int>> orderedGroups(m);

        for(int item : itemOrder) {
            orderedGroups[group[item]].push_back(item);
        }

        // Construct final answer
        vector<int> ans;

        for(int g : groupOrder) {
            for(int item : orderedGroups[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
