#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<long long> placedCoins(vector<vector<int>>& edges, vector<int>& cost) {
        int n = cost.size();
        vector<long long> res(n, 0);
        vector<vector<int>> adj(n);
        
        // Build adjacency list
        for (const auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }

        // DFS function returns up to 5 important elements
        function<vector<int>(int, int)> dfs = [&](int node, int parent) {
            vector<int> vals = {cost[node]};
            for (int neighbor : adj[node]) {
                if (neighbor != parent) {
                    vector<int> child_vals = dfs(neighbor, node);
                    vals.insert(vals.end(), child_vals.begin(), child_vals.end());
                }
            }

            sort(vals.begin(), vals.end());
            int sz = vals.size();

            // Calculate max product
            if (sz < 3) {
                res[node] = 1;
            } else {
                long long a = 1LL * vals[0] * vals[1] * vals[sz - 1];
                long long b = 1LL * vals[sz - 3] * vals[sz - 2] * vals[sz - 1];
                res[node] = max(0LL, max(a, b));
            }

            // Keep only 5 most important numbers: 2 smallest, 3 largest
            vector<int> trimmed;
            if (sz <= 5) return vals;

            trimmed.push_back(vals[0]);
            trimmed.push_back(vals[1]);
            trimmed.push_back(vals[sz - 3]);
            trimmed.push_back(vals[sz - 2]);
            trimmed.push_back(vals[sz - 1]);
            return trimmed;
        };

        dfs(0, -1);
        return res;
    }
};
