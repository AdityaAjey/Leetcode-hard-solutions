#include<bits/stdc++.h>
using namespace std;
class Solution {
    int k;
    vector<int> nums;
    int dp[100][101][101];
    int dfs(int index, int op1, int op2){
        if(index==nums.size()) return 0;
        if(dp[index][op1][op2]!=-1) return dp[index][op1][op2];
        int res = nums[index] + dfs(index+1,op1,op2);
        if(op1) res = min(res, (nums[index]+1)/2 + dfs(index+1,op1-1,op2));
        if(op2 && nums[index]>=k) res = min(res, nums[index]-k + dfs(index+1,op1,op2-1));
        if(op1 && op2){
            if(nums[index]>=k) res = min(res, (nums[index]-k+1)/2 + dfs(index+1,op1-1,op2-1));
            if((nums[index]+1)/2>=k) res = min(res, (nums[index]+1)/2-k + dfs(index+1,op1-1,op2-1));
        }
        return dp[index][op1][op2] = res;
    }
public:
    int minArraySum(vector<int>& nums, int k, int op1, int op2) {
        this->k = k;
        this->nums = nums;
        memset(dp,-1,sizeof(dp));
        return dfs(0,op1,op2);
    }
};