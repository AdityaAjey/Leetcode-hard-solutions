#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestEqualSubarray(vector<int>& nums, int k) {
        int n = nums.size(), i = 0, maxf = 0;
        unordered_map<int,int> freq;
        for(int j=0;j<n;j++){
            maxf = max(maxf, ++freq[nums[j]]);
            if(j-i+1-maxf>k)
                --freq[nums[i++]];
        }
        return maxf;
    }
};