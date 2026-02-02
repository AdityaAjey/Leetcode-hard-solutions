#include<bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> comp;
    vector<int> compsizes;
    int totalcomponents = 0;
    // wrong code as I assumed that I am making it dormant not removing all connections
public:
    int minMalwareSpread(vector<vector<int>>& graph, vector<int>& initial) {
        int n = graph.size();
        comp = vector<int>(n,-1);
        for(int i=0;i<n;i++){
            if(comp[i]!=-1) continue;
            queue<int> bfs;
            comp[i] = totalcomponents;
            bfs.push(i);
            int size = 0;
            while(!bfs.empty()){
                int curr = bfs.front();
                bfs.pop();
                size++;
                for(int j=0;j<n;j++){
                    if(graph[curr][j] && comp[j]==-1){
                        bfs.push(j);
                        comp[j] = totalcomponents;
                    }
                }
            }
            compsizes.push_back(size);
            totalcomponents++;
        }
        vector<int> infected(totalcomponents,0);
        int res = -1;
        for(int x:initial)  infected[comp[x]]++;
        for(int i=0;i<totalcomponents;i++){
            if(infected[i]==1){
                if(res==-1 || compsizes[res]<compsizes[i]) res = i;
                if(compsizes[res]==compsizes[i]) res = min(res,i);
            }
        }
        if(res==-1){
            res = 500;
            for(int x:initial)
                res = min(res,x);
        }
        return res;
    }
};



class Solution {
    vector<int> parent;
    vector<int> size;
    int find(int x){
        if(x!=parent[x]){
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }
    void merge(int a, int b){
        int x = find(a);
        int y = find(b);
        if(x!=y){
            if(size[x]<size[y]){
                parent[x] = y;
                size[y] += size[x];
            }
            else{
                parent[y] = x;
                size[x] += size[y];
            }
        }
        return;
    }
public:
    int minMalwareSpread(vector<vector<int>>& graph, vector<int>& initial) {
        int n = graph.size();
        parent.resize(n);
        size = vector<int>(n,1);
        for(int i=0;i<n;i++)    parent[i] = i;
        vector<bool> isclean(n,true);
        for(int x:initial) isclean[x] = false;
        for(int i=0;i<n;i++){
            if(!isclean[i]) continue;
            for(int j=i+1;j<n;j++){
                if(isclean[j] && graph[i][j]) merge(i,j);
            }
        }
        std::vector<int> infectedClustersCount(n, 0);
        std::unordered_map<int, std::unordered_set<int>> infectedClusterRoots;
        for (int infectedNode : initial) {
            unordered_set<int> reachableclusters;
            for(int j=0;j<n;j++){
                if(isclean[j] && graph[infectedNode][j]) reachableclusters.insert(find(j));
                
            }
            for(int root:reachableclusters) infectedClustersCount[root]++;
            infectedClusterRoots[infectedNode] = reachableclusters;
        }
        int maxcluster = -1; // can't put 0 as some infected nodes will have 0 impacr
        int nodetoremove = 0;
        for(auto& [infectedNode, roots] : infectedClusterRoots){
            int clustersize = 0;
            for(int root:roots) if(infectedClustersCount[root]==1) clustersize += size[root];
            if(clustersize>maxcluster || (clustersize==maxcluster && nodetoremove>infectedNode)){
                nodetoremove = infectedNode;
                maxcluster = clustersize;
            }
        }
        return nodetoremove;
    }
};

// 18 de 30 flexi 18 honours rnd krna hoga iss sem 24 core 12 honours cs 791 cs 602 honours cs 618 cs 405 cs 757 de ps 635 flexi cs 663 cs 747 cs 765 