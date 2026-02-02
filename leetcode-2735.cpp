#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minCost(vector<int>& nums, int x) {
        int n = nums.size();
        long long cost = LLONG_MAX, prevcost = 0;
        int minindex = 0;
        for(int i=1;i<n;i++)    if(nums[minindex]>nums[i]) minindex = i;
        unordered_set<int> bought;
        for(int rot=0;rot<n;rot++){
            long long currcost = x*rot;
            for(int i=0;i<n;i++){
                if(bought.count(i)) continue;
                if((i+rot)%n==minindex){
                    bought.insert(i);
                    prevcost += nums[minindex];
                    continue;
                }
                currcost += nums[(i+rot)%n];
            }
            cost = min(cost,currcost+prevcost);
        }
        return cost;
    }
};
// the problem with above solution is we fix the price only when we get to minindex
class Solution {
public:
    long long minCost(vector<int>& A, int x) {
        int n = A.size();
        vector<long long> res(n);
        for (int i = 0; i < n; i++) {
            res[i] += 1L * i * x;
            int cur = A[i];
            for (int k = 0; k < n; k++) {
                cur = min(cur, A[(i + k) % n]);
                res[k] += cur; // notice we do increment at index k in res not i we maintain prices of each item after k rotation and add at index k in res array
            }
        }
        return *std::min_element(res.begin(), res.end());
    }

};