#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> stones;
    // vector<int> &stones; You're storing a reference vector<int>& stones as a class member — which is dangerous 
    // if the referenced vector is destroyed (e.g. stack frame exit)
    vector<vector<int>> dp;
    int n;
    int dfs(int index, bool alice){
        if(index==n)  return 0;
        if(dp[index][alice]!=INT32_MIN) return dp[index][alice];
        int res = dfs(index+1,!alice) + stones[index] * (alice?1:-1);
        int sum = stones[index];
        for(int i=1;i<3 && index+i<n;i++){
            sum += stones[index+i];
            if(alice){
                res = max(res, dfs(index+i+1,false)+sum);
            }
            else{
                res = min(res, dfs(index+i+1,true)-sum);
            }
        }
        return dp[index][alice] = res;
    }
public:
    string stoneGameIII(vector<int>& stoneValue) {
        n = stoneValue.size();
        stones = stoneValue;
        dp = vector<vector<int>>(n,vector<int>(2,INT32_MIN));
        int maxdiff = dfs(0,true);
        if(maxdiff>0) return "Alice";
        if(maxdiff<0) return "Bob";
        return "Tie";
    }
};
// we don't need al states we just need next 3 ones
string stoneGameIII(vector<int>& A) {
    vector<int> dp(4);
    for (int i = A.size() - 1; i >= 0; --i) {
        dp[i % 4] = -1e9;
        for (int k = 0, take = 0; k < 3 && i + k < A.size(); ++k)
            dp[i % 4] = max(dp[i % 4], (take += A[i + k]) - dp[(i + k + 1) % 4]);
    }
    return dp[0] == 0 ? "Tie" : (dp[0] > 0 ? "Alice" : "Bob");
}

// 602 -11 618- 9 405-5 635-10 747 - 14 757
//757 12 765 - 9 767 - 6 791 -12 790-13
// ps 635 - 6 ps 643 11 hs 404 2

// cs 602 765 635 757 767 635 ps 635 hs 404