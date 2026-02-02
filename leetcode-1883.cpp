#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSkips(vector<int>& dist, int speed, int hoursBefore) {
        // dp state of [index][skips]
        int n = dist.size();
        int dp[1001][1000];
        memset(dp,0,sizeof(dp));
        for(int i=n-1;i>=0;i--){
            for(int skip=0;skip<n;skip++){
                int distance_no_skip = ((dist[i]+speed-1)/speed)*speed;
                if(i==n-1) distance_no_skip = dist[i];
                dp[i][skip] = dp[i+1][skip] + distance_no_skip;
                if(skip && dist[i]%speed){
                    dp[i][skip] = min(dp[i][skip],dist[i]+dp[i+1][skip-1]);
                }
            }
        }
        for(int skip=0;skip<n;skip++){
            if(dp[0][skip]<=1L*speed*hoursBefore) return skip;
        }
        return -1;
    }
};