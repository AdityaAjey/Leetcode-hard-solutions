#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxNumberOfAlloys(int n, int k, int budget, vector<vector<int>>& composition, vector<int>& stock, vector<int>& cost) {
        int res = 0;
        int temp=0;
        //int r=budget;
        long temp0=budget;
        for(int i=0;i<n;i++)
        {
            temp0=temp0+(long)cost[i]*stock[i];
            temp=temp+cost[i];
        }
        int r=temp0/temp; // r is upper bound and I got it form someone else I convert all stock to money and divide that money by cost of 1 alloy
        for(int i=0;i<k;i++){
            int start = 0, end = r;
            while(start<=end){
                int mid = start + (end-start)/2;
                long long totalcost = 0;
                for(int j=0;j<n;j++){
                    totalcost += max(0LL,1LL*composition[i][j]*mid-stock[j]) * cost[j];
                }
                if(totalcost<=budget){
                    res = max(res,mid);
                    start = mid+1;
                }
                else end = mid-1;
            }
        }
        return res;
    }
};