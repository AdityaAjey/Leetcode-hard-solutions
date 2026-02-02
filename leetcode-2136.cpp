#include<bits/stdc++.h>
using namespace std;
class Solution {
    // this method is like geeting the answer from the end result
    // the idea is you can't make  the plantime overlap so you do it with grow times
    // the main idea was that you don't mix the plantime of two plants
public:
    int earliestFullBloom(vector<int>& plantTime, vector<int>& growTime) {
        // my approach is greedy largest growtimefirst
        int n = plantTime.size();
        vector<pair<int, int>> times;
        for(int i=0;i<n;i++){
            times.push_back({growTime[i],plantTime[i]});
        }
        sort(times.begin(),times.end());
        int res = 0;
        for(auto [g, p] : times){
            res = max(res,g) + p;
        }
        return res;
    }
};
// my original thought I need to stick to my ways
class Solution {
public:
    int earliestFullBloom(vector<int>& plantTime, vector<int>& growTime) {
        int n = plantTime.size();
        // growTime larger first
        vector<pair<int, int>> times(n);
        for (int i = 0; i < n; i++) {
            times[i].first = -growTime[i];
            times[i].second = plantTime[i];
        }
        sort(times.begin(), times.end());
        int tot = 0;
        int cur = 0;
        for (int i = 0; i < n; i++) {
            tot = max(tot, cur + times[i].second - times[i].first);
            cur += times[i].second;
        }
        return tot;
    }
};