#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isGoodArray(vector<int>& nums) {
        int cd = nums[0];
        for(int i=0;i<nums.size();i++){
            cd = __gcd(nums[i],cd);
        }
        return cd==1;
        // the learning is diff between gcd() and __gcd() functions
    }
};