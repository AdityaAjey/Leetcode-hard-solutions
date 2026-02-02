#include<bits/stdc++.h>
using namespace std;

class Solution {
    // normal bfs problem
    int dir[4][2] = {{0,1},{1,0},{-1,0},{0,-1}};
public:
    int shortestPath(vector<vector<int>>& grid, int k) {
        int m = grid.size();
        int n = grid[0].size();
        vector<vector<int>> visited(m,vector<int>(n,-1));
        queue<vector<int>> bfs;
        bfs.push({0,0,k});
        visited[0][0] = k;
        int steps = 0;
        while(!bfs.empty()){
            int s = bfs.size();
            while(s--){
                auto x = bfs.front();
                bfs.pop();
                if(x[0]==m-1 && x[1]==n-1) return steps;
                for(int i=0;i<4;i++){
                    int nx = x[0] + dir[i][0];
                    int ny = x[1] + dir[i][1];
                    if(nx<0 || nx==m || ny<0 || ny==n) continue;
                    if(visited[nx][ny]>=x[2]) continue; // x[2] is the number you can remove from nx,ny included
                    if(grid[nx][ny]){
                        if(x[2]){
                            bfs.push({nx,ny,x[2]-1});
                            visited[nx][ny] = max(x[2]-1,visited[nx][ny]);
                        }
                    }
                    else {
                        bfs.push({nx,ny,x[2]});
                        visited[nx][ny] = max(x[2],visited[nx][ny]);
                    }
                }
            }
            steps++;
        }
        return -1;
    }
};
// you have a major compilation error because of this line:

// cpp
// Copy
// Edit
// bfs.emplace(0,0,k);  // ❌ Invalid syntax
// This does not work because emplace() with multiple arguments is not valid for a queue<vector<int>>. The vector<int> constructor only takes one initializer list or a single argument.