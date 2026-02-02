#include <bits/stdc++.h>
using namespace std;
class Solution {
    const int mod = 1e9+7;
public:
    int numberOfPaths(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size();
        int dp[m][n][k];
        memset(dp,0,sizeof(dp));
        dp[0][0][grid[0][0]%k] = 1;
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                for(int r=0;r<k;r++){
                    if(i) dp[i][j][(r+grid[i][j])%k] = (dp[i][j][(r+grid[i][j])%k]+dp[i-1][j][r])%mod;
                    if(j) dp[i][j][(r+grid[i][j])%k] = (dp[i][j][(r+grid[i][j])%k]+dp[i][j-1][r])%mod;
                }
            }
        }
        return dp[m-1][n-1][0];
    }
};