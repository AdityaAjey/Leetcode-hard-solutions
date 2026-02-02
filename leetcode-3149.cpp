#include<bits/stdc++.h>
using namespace std;
class Solution {
    int dp[14][16384], val[14][16384];
    int dfs(uint32_t mask, int last,vector<int>& nums){
        if (__builtin_popcount(mask) == nums.size())
            return abs(last - nums[0]);
        if(dp[last][mask]<0){
            dp[last][mask] = INT32_MAX;
            for(int i=1;i<nums.size();i++){
                if(mask & (1<<i)) continue;
                int temp = abs(last-nums[i]) + dfs(mask+(1<<i), i, nums);
                if(temp<dp[last][mask]){
                    dp[last][mask] = temp;
                    val[last][mask] = i;
                }
            }
        }
        return dp[last][mask];
    }
public:
    vector<int> findPermutation(vector<int>& nums) {
        int n = nums.size();
        // like dp only relative ordere matters if you rotate a perm it's same score 
        // you need a bitmask and last number all perm will start with 0 as you rotate to bring 0 in start
        memset(dp,-1,sizeof(dp));
        dfs(1,0,nums);
        vector<int>res(n,0);
        for(int i=1,mask=1;i<n;i++){
            res[i] = (val[res[i-1]][mask]);
            mask += (1<<res[i]);
        }
        return res;
    }
};