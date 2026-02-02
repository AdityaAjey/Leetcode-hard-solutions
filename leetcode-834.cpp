#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> sumOfDistancesInTree(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        for(const auto& y:edges){
            adj[y[0]].push_back(y[1]);
            adj[y[1]].push_back(y[0]);
        }
        vector<int> parent(n);
        parent[0] = -1;
        queue<int> bfs;
        bfs.push(0);
        int dist = 0;
        vector<int> sum(n,0);
        while(!bfs.empty()){
            int s = bfs.size();
            sum[0] += dist*s;
            while(s--){
                int curr = bfs.front();
                bfs.pop();
                for(int x:adj[curr]){
                    if(x!=parent[curr]){
                        bfs.push(x);
                        parent[x] = curr;
                    }
                }
            }
            dist++;
        }
        bfs.push(0);
        while(!bfs.empty()){
            int curr = bfs.front();
            bfs.pop();
            if(parent[curr]!=-1){
                sum[curr] = sum[parent[curr]] + n - 2*adj[curr].size();//- (adj[curr].size()-1) + (n) - (adj[curr].size()+1);
            }
            for(int x:adj[curr])
                if(x!=parent[curr])
                    bfs.push(x);                              
        }
        return sum;
    }
};
// I have done a mistake the size of subtree at curr is not equal to its subtree size


class Solution {
public:
    vector<int> res, count;
    vector<vector<int>> adj;
    
    void dfs1(int node, int parent) {
        for (int child : adj[node]) {
            if (child == parent) continue;
            dfs1(child, node);
            count[node] += count[child];
            res[node] += res[child] + count[child];
        }
    }

    void dfs2(int node, int parent, int n) {
        for (int child : adj[node]) {
            if (child == parent) continue;
            res[child] = res[node] - count[child] + (n - count[child]);
            dfs2(child, node, n);
        }
    }

    vector<int> sumOfDistancesInTree(int n, vector<vector<int>>& edges) {
        adj.assign(n, {});
        for (const auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }
        res.assign(n, 0);
        count.assign(n, 1);  // each node is a subtree of size 1
        
        dfs1(0, -1);          // post-order DFS
        dfs2(0, -1, n);       // pre-order DFS
        
        return res;
    }
};
