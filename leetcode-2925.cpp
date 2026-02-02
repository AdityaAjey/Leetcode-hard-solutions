#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    array<long long, 2> dfs(int i, int p, vector<vector<int>> &al, vector<int>& val) {
        long long all = 0, healthy = 0;
        bool isLeaf = true;

        for (int j : al[i]) {
            if (j != p) {
                isLeaf = false;
                auto [all_j, healthy_j] = dfs(j, i, al, val);
                all += all_j;
                healthy += healthy_j;
            }
        }

        if (isLeaf) {
            // At a leaf node, you cannot remove its value (operation can't be performed here)
            return { val[i], 0 };
        }
        // healthy -= val[i];
        return { all + val[i], max(all,healthy + val[i]) };
    }
long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
    vector<vector<int>> al(edges.size() + 1);
    for (const auto& e : edges) {
        al[e[0]].push_back(e[1]);
        al[e[1]].push_back(e[0]);
    }
    return dfs(0, -1, al, values)[1];
}
};