#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countSubarrays(vector<int>& nums, int k) {
        int n = nums.size(), res = 0;
        unordered_map<int, int> cnt;
        int p = -1;
        for(int i=0;i<n;i++) if(nums[i]==k) {p = i; break;}
        cnt[0] = 1; // at p we have balance 0
        for(int i=p+1,bal = 0 ;i<n;i++){
            bal += nums[i]<k?-1:1;
            cnt[bal]++;
        } // cnt has the freq of balnces on right of p
        // the learning from this was to read question decsription religiously
        for(int i=p,bal=0;i>=0;i--){
            bal += nums[i]==k?0:nums[i]<k?-1:1;
            res += cnt[-bal] + cnt[-bal+1];
        }
        return res;
    }
};