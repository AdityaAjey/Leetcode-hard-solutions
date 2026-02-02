#include <bits/stdc++.h>
using namespace std;
// I didn't look that the index i<j
class Solution {
public:
    long long numberOfPairs(vector<int>& nums1, vector<int>& nums2, int diff) {
        int n = nums1.size();
        vector<int> arr(n);
        for (int i = 0; i < n; ++i)
            arr[i] = nums1[i] - nums2[i];

        multiset<int> seen;
        long long count = 0;

        // Traverse from right to left to ensure j > i
        for (int i = n - 1; i >= 0; --i) {
            // Count elements in seen such that x >= arr[i] - diff
            // i.e., lower_bound for (arr[i] - diff)
            count += distance(seen.lower_bound(arr[i] - diff), seen.end());

            // Insert current element into seen set
            seen.insert(arr[i]);
        }

        return count;
    }
};
//THis gives tle

class Solution {
    int diff;
    long long mergecount(vector<int>& nums, int start, int end){
        if(start>=end) return 0;
        int mid = start + (end-start)/2;
        long long count = mergecount(nums,start,mid) + mergecount(nums,mid+1,end);
        for(int i=start,j=mid+1;i<=mid;i++){
            while(j<=end && nums[i]>nums[j]+diff) j++;
            count += (end-j+1);
        }
        int size = end-start+1;
        int tmp[size];
        for(int i=start,j=mid+1,k=0;(i<=mid || j<=end) && k<size; /*no increment here*/){
            if(j>end || (i<=mid && nums[i]<=nums[j])) tmp[k++] = nums[i++];
            else tmp[k++] = nums[j++];
        }
        for(int i=0;i<size;i++) nums[i+start] = tmp[i];
        return count;
    }
public:
    long long numberOfPairs(vector<int>& nums1, vector<int>& nums2, int diff) {
        this->diff = diff;
        int n = nums1.size();
        for(int i=0;i<n;i++) nums1[i] = nums1[i]-nums2[i];
        return mergecount(nums1,0,n-1);
    }
};
