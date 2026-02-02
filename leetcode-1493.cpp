#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        // sliding window which does not shrink is the key
        int i=0,j,k=1; // k is number of 0s allowed
        for(j=0;j<nums.size();j++){
            if(nums[j]==0) k--;
            if(k<0 && nums[i++]==0) k++;
        }
        return j-i-1; // dlete 1 elment na
    }
};