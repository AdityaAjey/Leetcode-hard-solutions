#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minCostToEqualizeArray(vector<int>& nums, int cost1, int cost2) {
        int maxi = *max_element(nums.begin(),nums.end());
        if(cost1*2<=cost2){
            int res = 0;
            for(int x:nums){
                res += cost1*(maxi-x);
            }
            return res;
        }
        
    }
};