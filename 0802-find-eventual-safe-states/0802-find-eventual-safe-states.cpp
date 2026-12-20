class Solution {
public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> state(n, 0); // 0: unvisited, 1: visiting, 2: safe

        auto dfs = [&](auto& self, int node) -> bool {
            if (state[node] != 0) {
                return state[node] == 2;
            }

            state[node] = 1; // Mark as currently visiting
            for (int next : graph[node]) {
                if (!self(self, next)) {
                    return false; // Leads to a cycle or unsafe node
                }
            }

            state[node] = 2; // All outgoing paths are safe
            return true;
        };

        vector<int> safeNodes;
        for (int i = 0; i < n; ++i) {
            if (dfs(dfs, i)) {
                safeNodes.push_back(i);
            }
        }
        return safeNodes;
    }
};