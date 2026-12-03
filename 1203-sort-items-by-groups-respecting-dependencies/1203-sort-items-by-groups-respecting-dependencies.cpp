
class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {
        int totalGroups = m;
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = totalGroups++;
            }
        }
        vector<vector<int>> groupItems(totalGroups);
        for (int i = 0; i < n; i++) {
            groupItems[group[i]].push_back(i);
        }
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(totalGroups);
        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(totalGroups, 0);
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                int g1 = group[prev];
                int g2 = group[i];
                if (g1 == g2) {
                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;
                } 
                else {
                    groupGraph[g1].push_back(g2);
                    groupIndegree[g2]++;
                }
            }
        }
        queue<int> q;
        for (int i = 0; i < totalGroups; i++) {
            if (groupIndegree[i] == 0) {
                q.push(i);
            }
        }
        vector<int> groupOrder;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            groupOrder.push_back(u);
            for (int v : groupGraph[u]) {
                groupIndegree[v]--;
                if (groupIndegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        if (groupOrder.size() != totalGroups) return {};
        vector<int> ans;
        for (int g : groupOrder) {
            queue<int> itemsQueue;
            int count = 0;
            for (int item : groupItems[g]) {
                if (itemIndegree[item] == 0) {
                    itemsQueue.push(item);
                }
            }
            while (!itemsQueue.empty()) {
                int u = itemsQueue.front();
                itemsQueue.pop();
                ans.push_back(u);
                count++;
                for (int v : itemGraph[u]) {
                    itemIndegree[v]--;
                    if (itemIndegree[v] == 0) {
                        itemsQueue.push(v);
                    }
                }
            }
            if (count != groupItems[g].size()) {
                return {};
            }
        }
        return ans;
    }
};
