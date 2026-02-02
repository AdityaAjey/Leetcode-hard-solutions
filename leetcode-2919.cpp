#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minIncrementOperations(vector<int>& nums, int k) {
        deque<int> q;
        long long ops = 0;
        int n = nums.size();
        if(n<3) return 0;
        for(int i=0;i<n;i++){
            if(!q.empty() && q.front()<=i-3) q.pop_front();
            while(!q.empty()&&nums[q.back()]<=nums[i]) q.pop_back();
            q.push_back(i);
            
            if(i>1){ops += max(k-nums[q.front()],0);
            nums[q.front()] = max(k,nums[q.front()]);}
        }
        return ops;
    }
};
// I was outfoxxed here I thougt sliding window but [43,31,14,4]
// k = 73 showed that we need dp
    long long minIncrementOperations(vector<int>& A, int k) {
        long long dp1 = 0, dp2 = 0, dp3 = 0, dp;
        for (int& a: A) {
            dp = min(dp1, min(dp2, dp3)) + max(k - a, 0);
            dp1 = dp2;
            dp2 = dp3;
            dp3 = dp;
        }
        return min(dp1, min(dp2, dp3));
    }