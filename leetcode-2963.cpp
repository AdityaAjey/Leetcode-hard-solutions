#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfGoodPartitions(vector<int>& nums) {
        int n = nums.size(), res = 1, mod = 1e9+7;
        unordered_map<int, int> last;
        for(int i=0;i<n;i++){
            last[nums[i]] = i;
        }
        for(int i=0,j=0;i<n;i++){
            res = i>j ? (res<<1)%mod:res;
            j = max(j,last[nums[i]]); // j is the last index at which a repeated number appears in other words it's the end of current subarray
            // so when you start a new subarray multiply by 2
        }
        return res;
    }
};