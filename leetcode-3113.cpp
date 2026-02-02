#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long numberOfSubarrays(vector<int>& nums) {
        int n = nums.size();
        long long res  = 0;
        stack<int> prev; // stores previous greater
        unordered_map<int, deque<int>> prevind;
        for(int i=0;i<n;i++){
            while(!prev.empty() && nums[prev.top()]<=nums[i]) prev.pop();
            if(!prev.empty()){
                int index = prev.top();
                // find indices greater than prev.top()
                while(!prevind[nums[i]].empty() && prevind[nums[i]].front()<=index) prevind[nums[i]].pop_front();
            }
            prevind[nums[i]].push_back(i);
            prev.push(i); // left this by mistake
            res += prevind[nums[i]].size();       
        }
        return res;
    }
};

// instead of deque I can use vectors and do binary search to get indices greater than prev greater element
// more memory but less time
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long numberOfSubarrays(vector<int>& nums) {
        int n = nums.size();
        long long res  = 0;
        stack<int> prev;  // stores previous greater element indices
        unordered_map<int, vector<int>> prevind;  // store sorted indices for each value

        for (int i = 0; i < n; ++i) {
            while (!prev.empty() && nums[prev.top()] <= nums[i])
                prev.pop();

            if (!prev.empty()) {
                int index = prev.top();

                // Binary search to find first index greater than 'index'
                auto& v = prevind[nums[i]];
                auto it = lower_bound(v.begin(), v.end(), index + 1); // strictly greater than index
                res += v.end() - it;
            } else {
                res += prevind[nums[i]].size();  // all indices are valid
            }
            res++; // to account for 1 length subarray
            prevind[nums[i]].push_back(i);  // insert current index
            prev.push(i);                   // update monotonic stack
        }

        return res;
    }
};

long long numberOfSubarrays(vector<int>& A) {
    // elegant solution 
    // so the stack is decreasing we will pop elements less than nums[i] and in the end we will have elements>= nums[i]
    // we need the count of these elements equal to nums[i] in stack so a good way is to store the frequency with elements in stack
    vector<vector<int>> stack;
    long long res = 0;
    for (int& a : A) {
        while (!stack.empty() && stack.back()[0] < a)
            stack.pop_back();
        if (stack.empty() || stack.back()[0] != a)
            stack.push_back({a, 0});
        res += ++stack.back()[1];
    }
    return res;
}