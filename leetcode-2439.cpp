#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimizeArrayValue(vector<int>& nums) {
        int ans = 0, n = nums.size();
        long long prefix = 0;
        for (int i = 0; i < n; i++)
        {
            prefix += nums[i];
            ans = max(1LL*ans,(prefix+i)/i+1);
        }
        return ans;
    }
};