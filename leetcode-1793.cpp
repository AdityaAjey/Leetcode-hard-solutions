#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumScore(vector<int>& nums, int k) {
        int n = nums.size(), res = nums[k], left = k, right = k, currmin = nums[k];
        while(left > 0 || right < n - 1){
            if ((left > 0 ? nums[left - 1]: 0) < (right < n - 1 ? nums[right + 1] : 0)) {
                right++;
                currmin = min(currmin, nums[right]);
            } else {
                left--;
                currmin = min(currmin, nums[left]);
            }
            res = max(res, currmin*(right-left+1));
        }
        return res;
    }
};