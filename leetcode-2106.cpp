#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxTotalFruits(vector<vector<int>>& fruits, int startPos, int k) {
        int n = fruits.size();
        vector<int> prefix(1+max(fruits[n-1][0],startPos),0);
        for(int i=0;i<n;i++)    prefix[fruits[i][0]] = fruits[i][1];
        int m = prefix.size();
        int curr = prefix[startPos];
        for(int i=1;i<m;i++){
            prefix[i] += prefix[i-1];
        }
        int res = 0;
        for(int step=0;startPos-step>=0 && step<=k;step++){ // earlier i put step from 1 but it can be 0 also where k is 0
            int fruits = prefix[startPos];
            if(startPos-step) fruits-=prefix[startPos-step-1];
            if(k-2*step>0 ) fruits += prefix[min(startPos+k-2*step,m-1)] - prefix[startPos];
            res = max(res,fruits);
        }
        for(int step=0;startPos+step<m && step<=k;step++){
            int fruits = prefix[startPos+step];
            if(startPos) fruits-=prefix[startPos-1];
            if(k-2*step>0 && startPos) fruits += (prefix[startPos-1]) - ((startPos-k+2*step-1)<0?0:prefix[startPos-k+2*step-1]);
            res = max(res,fruits);
        }
        return res;
    }
};