#include <bits/stdc++.h>
using namespace std;
// prefix sum mein hamesha long long
class Solution {
    int low,high;
    int mergecount(vector<long long>& nums, int start, int end){
        if(start>=end) return 0;
        int mid = start + (end-start)/2;
        int count = mergecount(nums,start,mid) + mergecount(nums,mid+1,end);
        for(int i=start,j1=mid+1,j2=mid+1;i<=mid;i++){
            while(j1<=end && nums[j1]<nums[i]+low) j1++;
            while(j2<=end && nums[j2]<=nums[i]+high) j2++;
            count += j2-j1;
        }
        int size = end-start+1;
        long long tmp[size];
        for(int i=start,j=mid+1,k=0;(i<=mid || j<=end) && k<size; /*no increment here*/){
            if(j>end || (i<=mid && nums[i]<=nums[j])) tmp[k++] = nums[i++];
            else tmp[k++] = nums[j++];
        }
        for(int i=0;i<size;i++) nums[i+start] = tmp[i];
        return count;
    }
public:
    int countRangeSum(vector<int>& nums, int lower, int upper) {
        int n = nums.size();
        vector<long long> prefix(n+1,0);
        for(int i=0;i<n;i++) prefix[i+1] = prefix[i] + nums[i];
        low = lower;
        high = upper;
        return mergecount(prefix,0,n);
    }
};