#include<bits/stdc++.h>
using namespace std;
// the first learning was hashing using bit shifts
// then using map of map of int to int like I did in NK test
class Solution {
public:
    int maxProduct(vector<int>& nums, int k, int limit) {
        int n = nums.size();
        int sum = 0;
        for(int x : nums) sum += x;
        if( k > sum || k < -sum ) return -1; // without this line tle is sure in c++
        unordered_map<long, unordered_map<int,int>> dp;
        function<int(int,int,int,int,int)> dfs = [&](int i, int sum, int product, bool sign, int taken) -> int {
            if(i==n) return sum==k && taken && product<=limit? product:-1;
            long state = taken | (sign<<1) | (i<<2) | (product<<10);
            int parity = sign?1:-1;
            if(dp.count(state) && dp[state].count(sum)) return dp[state][sum];
            int x = dfs(i+1,sum,product,sign,taken);
            x = max(x,dfs(i+1,sum+parity*nums[i],min(limit+1,product*nums[i]),!sign,1));
            return dp[state][sum] = x;
        };
        int res = dfs(0,0,1,1,0); 
        return res;
    }
};