#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numBusesToDestination(vector<vector<int>>& routes, int source, int target) {
        if(source==target) return 0;
        int n = routes.size(); // n is number of routes
        unordered_map<int,vector<int>> path;//map from stops to routes
        queue<int> bfs;
        vector<int> visited(n,false);
        for(int i=0;i<n;i++){
            for(int x:routes[i]){
                if(x==source) {bfs.push(i);visited[i] = true;}
                path[x].push_back(i);
            }
        }
        int steps = 1;
        while(!bfs.empty()){
            int s = bfs.size();
            while(s--){
                int curr = bfs.front();
                bfs.pop();
                for(int x:routes[curr]){
                    if(x==target) return steps;
                    for(int route:path[x]){
                        if(!visited[route]){
                            bfs.push(route);
                            visited[route] = true;
                        }
                    }
                }
            }
            steps++;
        }
        return -1;
    }
};