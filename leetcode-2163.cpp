#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
class Solution {
public:
    long long minimumDifference(vector<int>& nums) {
        int n3 = nums.size(), n = n3/3;
        ll sum = 0;
        vector<ll> minsum(n+1,0);
        priority_queue<ll> heap;
        for(int i=0;i<n;i++){
            sum += nums[i];
            heap.push(nums[i]);
        }
        minsum[0] = sum;
        for(int i=n;i<2*n;i++){
            sum += nums[i];
            heap.push(nums[i]);
            sum -= heap.top();
            heap.pop();
            minsum[i-n+1] = sum;
        }
        priority_queue<ll, vector<ll>, greater<ll>> minheap;
        vector<ll> maxsum(n+1,0);
        sum = 0;
        for(int i=n3-1;i>=2*n;i--){
            sum += nums[i];
            minheap.push(nums[i]);
        }
        maxsum[0] = sum;
        for(int i=2*n-1;i>=n;i--){
            sum += nums[i];
            minheap.push(nums[i]);
            sum -= minheap.top();\
            minheap.pop();
            maxsum[2*n-i] = sum;
        }
        ll res = minsum[0] - maxsum[n];
        for(int i=1;i<=n;i++){
            res = min(res,minsum[i]-maxsum[n-i]);
        }
        return res;
    }
};