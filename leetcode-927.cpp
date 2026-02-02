#include<bits/stdc++.h>
using namespace std;
class Solution {
    // not tricky but implementation based I don't need to get some idea everywhere just old hard coded 
public:
    vector<int> threeEqualParts(vector<int>& arr) {
        int n = arr.size();
        vector<int> ones;
        for(int i=0;i<n;i++) if(arr[i]) ones.push_back(i);
        int m = ones.size();
        if(m%3) return {-1,-1};
        if(!m) return {0,2};
        int p1 = ones[0], p2 = ones[m/3-1];
        int p3 = ones[m/3], p4 = ones[2*m/3-1];
        int p5 = ones[2*m/3], p6 = ones[m-1];
        vector<int> part1(arr.begin() + p1, arr.begin() + p2 + 1); // takes terms from index p1 to index p2
        vector<int> part2(arr.begin() + p3, arr.begin() + p4 + 1);
        vector<int> part3(arr.begin() + p5, arr.begin() + p6 + 1);
        if(part1!=part2 || part2!=part3) return {-1,-1};
        int l1 = p3-p2-1;
        int l2 = p5-p4-1;
        int l3 = n-p6-1;
        if(l3>l2 || l3>l1) return {-1,-1};
        return {p2+l3,p4+l3+1};
    }
};