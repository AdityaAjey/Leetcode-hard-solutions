#include <bits/stdc++.h>
using namespace std;
class Solution {
    int n,m,k;
    // classic dp question
    const int mod = 1e9+7;
    int dp[50][101][51];
    int dfs(int index, int last, int score){
        if(index==n) return score==k?1:0;
        if(dp[index][last][score]!=-1) return dp[index][last][score];
        dp[index][last][score] = (1LL*dfs(index+1,last,score) * last)%mod; // I need to be careful while multiplying values in dp questions as they may be large
        for(int i = last+1;i<=m;i++){
            dp[index][last][score] = (dp[index][last][score] + dfs(index+1, i, score+1))%mod;
        }
        return dp[index][last][score];
    }
public:
    int numOfArrays(int n, int m, int k) {
        this->n = n;
        this->m = m;
        this->k = k;
        memset(dp,-1,sizeof(dp));
        return dfs(0,0,0);
    }
};