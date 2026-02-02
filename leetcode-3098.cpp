#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll get_hash(int i, int last, ll diff, ll taken){
    return i | (last<<6) | (taken<<12) | (diff<<18);
}
class Solution {
    static const int mod = 1e9+7;
public:
    int sumOfPowers(vector<int>& nums, int k) {
        int n = nums.size();
        sort(nums.begin(),nums.begin()+n);
        unordered_map<ll,int> dp;
        function<int(int,int,int,int)> dfs = [&](int i, int last, int taken, int diff) -> int{
            if(taken==k) return diff;
            if(i==n || taken>k || i>n-taken+k) return 0;
            ll state = get_hash(i,last,diff,taken);
            if(dp.count(state)) return dp[state];
            ll res = dfs(i+1,last,taken,diff);
            res += dfs(i+1,i,taken+1,taken==0?INT_MAX:min(nums[i]-nums[last],diff));
            return dp[state] = res % mod;
        };
        return dfs(0,0,0,INT32_MAX);
    }
};
// this taught me hashing