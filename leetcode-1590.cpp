#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSubarray(vector<int>& nums, int p) {
    long long total = 0; // use long for sum and prefix sum
    for (int x : nums) total = (total + x) % p;
    if (total == 0) return 0;

    unordered_map<int, int> prefixMap;
    prefixMap[0] = -1;
    int res = nums.size();
    long long prefix = 0;

    for (int i = 0; i < nums.size(); ++i) {
        prefix = (prefix + nums[i]) % p;
        int need = (prefix - total + p) % p;
        if (prefixMap.count(need)) {
            res = min(res, i - prefixMap[need]);
        }
        prefixMap[prefix] = i;
    }
    return res == nums.size() ? -1 : res;
}

};