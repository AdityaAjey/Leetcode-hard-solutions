#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumDifference(vector<int>& nums, int k) {
        unordered_set<int> prev;
        int res =INT32_MAX;
        for(int x:nums){
            unordered_set<int> curr;
            curr.insert(x);
            res = min(res,abs(k-x));
            for(int y:prev){
                res = min(res,abs(k-(y|x)));
                curr.insert(y|x);
            }
            prev = curr;
        }
        return res;
    }
};