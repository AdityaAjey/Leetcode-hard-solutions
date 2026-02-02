#include <bits/stdc++.h>
using namespace std;
// a great question the best line is line 40 if you reach any grid with value v within t teleport you can reach any smaller with teleport t
class Solution {
public:
    int minCost(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size();
        int V_max = 0;
        for (const auto& row : grid) {
            for (int val : row) {
                V_max = max(V_max, val);
            }
        }
        
        // dp[i][j][t]: min cost to (i,j) with exactly t teleports.
        vector<vector<vector<int>>> dp(m, vector<vector<int>>(n, vector<int>(k + 1, 1e9)));

        // --- Base Case: t = 0 (no teleports) ---
        dp[0][0][0] = 0;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (i > 0) dp[i][j][0] = min(dp[i][j][0], dp[i - 1][j][0] + grid[i][j]);
                if (j > 0) dp[i][j][0] = min(dp[i][j][0], dp[i][j - 1][0] + grid[i][j]);
            }
        }

        // --- Main Loop: t = 1 to k ---
        for (int t = 1; t <= k; ++t) {
            // a) Teleport Precomputation
            vector<int> min_cost_ge(V_max + 2, 1e9);
            // for (int v = V_max; v >= 0; --v) {
            //     min_cost_ge[v] = min_cost_ge[v + 1];
            // }
            for (int i = 0; i < m; ++i) {
                for (int j = 0; j < n; ++j) {
                    min_cost_ge[grid[i][j]] = min(min_cost_ge[grid[i][j]], dp[i][j][t - 1]);
                }
            }
            for (int v = V_max; v >= 0; --v) {
                min_cost_ge[v] = min(min_cost_ge[v], min_cost_ge[v + 1]);
            }

            // b) DP Update
            for (int i = 0; i < m; ++i) {
                for (int j = 0; j < n; ++j) {
                    int teleport_cost = min_cost_ge[grid[i][j]];
                    int move_down_cost = (i > 0) ? dp[i - 1][j][t] + grid[i][j] : 1e9;
                    int move_right_cost = (j > 0) ? dp[i][j - 1][t] + grid[i][j] : 1e9;
                    dp[i][j][t] = min({teleport_cost, move_down_cost, move_right_cost});
                }
            }
        }

        // --- Result ---
        return *min_element(dp[m - 1][n - 1].begin(), dp[m - 1][n - 1].end());
    } 
};



class Solution {
public:
    int minCost(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size();
        vector<pair<int, int>> points;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                points.push_back({i, j});
            }
        }
        sort(points.begin(), points.end(),
             [&](const auto& p1, const auto& p2) -> bool {
                 return grid[p1.first][p1.second] < grid[p2.first][p2.second];
             });
        vector<vector<int>> costs(m, vector<int>(n, INT_MAX));
        for (int t = 0; t <= k; t++) {
            int minCost = INT_MAX;
            for (int i = 0, j = 0; i < points.size(); i++) {
                minCost =
                    min(minCost, costs[points[i].first][points[i].second]);
                if (i + 1 < points.size() &&
                    grid[points[i].first][points[i].second] ==
                        grid[points[i + 1].first][points[i + 1].second]) {
                    continue;
                }
                for (int r = j; r <= i; r++) {
                    costs[points[r].first][points[r].second] = minCost;
                }
                j = i + 1;
            }
            for (int i = m - 1; i >= 0; i--) {
                for (int j = n - 1; j >= 0; j--) {
                    if (i == m - 1 && j == n - 1) {
                        costs[i][j] = 0;
                        continue;
                    }
                    if (i != m - 1) {
                        costs[i][j] =
                            min(costs[i][j], costs[i + 1][j] + grid[i + 1][j]);
                    }
                    if (j != n - 1) {
                        costs[i][j] =
                            min(costs[i][j], costs[i][j + 1] + grid[i][j + 1]);
                    }
                }
            }
        }
        return costs[0][0];
    }
};
// 2 things i am learning in dp is how to make dp states via hashing using << and other thing is to use range operations to reduce time complexity of algo
// pi = pj ^ i
/* pi ^ i = pj
if i==j i = pi^pj = 0 
hence, j>i always
i = n-1, j = n and pi = i
how do I get this 2^x thing
*/