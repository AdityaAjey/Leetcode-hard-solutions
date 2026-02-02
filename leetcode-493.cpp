#include <bits/stdc++.h>
using namespace std;

class Solution {
    int mergesort(vector<int>& nums,int start, int end){
        if(start>=end) return 0;
        int mid = start + (end-start)/2;
        int count = mergesort(nums,start,mid) + mergesort(nums,mid+1,end);
        for(int i=start,j=mid+1;i<=mid;i++){
            while(j<=end && nums[i]>1LL*nums[j]*2) j++;
            count += j - (mid + 1);
        }
        int size = end-start+1;
        vector<int> tmp(size);
        int i = start, j = mid + 1, k = 0;
        while (i <= mid || j <= end) {
            if (j>end || (i<=mid&&nums[i] <= nums[j])) // suppose j<=ned nd then you evaluate 2nd cond then if i>mid you face issues
                tmp[k++] = nums[i++];
                // I didn't think of putting i<=mid
            else 
                tmp[k++] = nums[j++];
        }
        
        for(int i=0;i<size;i++) nums[i+start] = tmp[i];
        
        return count;
    }
public:
    int reversePairs(vector<int>& nums) {
        return mergesort(nums,0,nums.size()-1);
    }
};