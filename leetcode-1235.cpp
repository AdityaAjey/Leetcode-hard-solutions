#include <bits/stdc++.h>
using namespace std;
class Solution {
    int n;
    int dp[50000];
    int dfs(int index, vector<int>& profit, vector<int>& next){
        if(index==n) return 0;
        if(dp[index]!=-1) return dp[index];
        return dp[index] = max(profit[index] + dfs(next[index],profit, next), dfs(index+1,profit, next));
    }
public:
    int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
        n = startTime.size();
       vector<pair<int,int>> times(n);
        for(int i=0;i<n;i++){
            times[i] = {startTime[i],endTime[i]};
        }
        vector<int> next(n);
        memset(dp,-1,sizeof(dp));
        sort(times.begin(),times.end());
        for(int i=0;i<n;i++){
            int res = n;
            int l = i+1, r = n-1;
            while(l<=r){
                int mid = l + (r-l)/2;
                if(times[mid].first>=times[i].second){
                    res = mid;
                    r = mid-1;
                }
                else l = mid+1;
            }
            next[i] = res;
        }
        return dfs(0,profit,next);
    }
};
// The issue is that the times array got sorted but the profit array was not so the issue 