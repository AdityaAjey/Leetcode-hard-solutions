#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> buildMatrix(int k, vector<vector<int>>& rowConditions, vector<vector<int>>& colConditions) {
        vector<int> row(k,0);
        int lastrow = 0;
        vector<vector<int>> adj(k);
        vector<int> indegree(k,0);
        for(const auto& y:rowConditions){
            adj[y[0]-1].push_back(y[1]-1);
            ++indegree[y[1]-1];
        }
        queue<int> kahn;
        for(int i=0;i<k;i++){
            if(!indegree[i])kahn.push(i);
        }
        while(!kahn.empty()){
            int curr = kahn.front();
            kahn.pop();
            row[curr] = lastrow++;
            for(int x:adj[curr]){
                --indegree[x];
                if(!indegree[x])kahn.push(x);
            }
        }
        if(lastrow!=k) return {};


        vector<int> col(k,0);
        int lastcol = 0;
        vector<vector<int>> adj2(k);
        vector<int> indegree2(k,0);
        for(const auto& y:colConditions){
            adj2[y[0]-1].push_back(y[1]-1);
            ++indegree2[y[1]-1];
        }
        queue<int> kahn2;
        for(int i=0;i<k;i++){
            if(!indegree2[i])kahn2.push(i);
        }
        while(!kahn2.empty()){
            int curr = kahn2.front();
            kahn2.pop();
            col[curr] = lastcol++;
            for(int x:adj2[curr]){
                --indegree2[x];
                if(!indegree2[x])kahn2.push(x);
            }
        }
        if(lastcol!=k) return {};
        vector<vector<int>> mat(k,vector<int>(k,0));
        for(int i=0;i<k;i++){
            mat[row[i]][col[i]] = i+1;
        }
        return mat;
    }
};