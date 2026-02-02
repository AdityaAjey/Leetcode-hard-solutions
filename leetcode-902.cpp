#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int atMostNGivenDigitSet(vector<string>& digits, int n) {
        string s = to_string(n);
        int k = s.size();
        vector<int> dp(k+1,0); // we start from back and dp[i] tells that from index i to end how many sequences we have less than s
        dp[k] = 1;
        //f(d<to_string(s[i])){                    dp[i] += pow(digits.size(), k-i-1);                }
        // this caused errors
        for(int i=k-1;i>=0;i--){
            for(string d:digits){
                if (d[0] < s[i]) {
                    dp[i] += pow(digits.size(), k - i - 1);
                } else if (d[0] == s[i]) {
                    dp[i] += dp[i + 1];
                }
            }
        }
        for(int i=1;i<k;i++){
            dp[0] += pow(digits.size(),i);
        }
        return dp[0];
    }
};