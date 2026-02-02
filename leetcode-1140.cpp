#include<bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> prefix;
    int dp[100][110][2];
    int n;
    int dfs(int index, int m, bool alice){
        if(index==n) return 0;
        if(dp[index][m][alice]!=INT_MIN)    return dp[index][m][alice];
        int res = (prefix[index+1] - prefix[index])*(alice?1:-1) + dfs(index+1,max(m,1),!alice);
        for(int x=2;x<=2*m && index+x<=n;x++){
            if(alice) res = max(res,(prefix[index+x] - prefix[index]) + dfs(index+x,max(m,x),!alice));
            if(!alice) res = min(res,(prefix[index+x] - prefix[index])*-1 + dfs(index+x,max(m,x),!alice));
        }
        return dp[index][m][alice] = res;
    }
public:
    int stoneGameII(vector<int>& piles) {
        this->n = piles.size();
        prefix.assign(n+1,0);
        for(int i=0;i<n;i++) prefix[i+1] = prefix[i] + piles[i];
        // memset(dp,INT32_MIN,sizeof(dp));
        // cout << dfs(0,1,true);
        for (int i = 0; i < 100; ++i)
            for (int j = 0; j < 110; ++j)
                dp[i][j][0] = dp[i][j][1] = INT_MIN; // the memset was the issue
        return (prefix[n]+dfs(0,1,true))/2;
    }/*
    We can use memset() to set all values as 0 or -1 for integral data types also. 
    It will not work if we use it to set as other values. The reason is simple, memset works byte by byte.
    */
};