#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumGood(vector<vector<int>>& statements) {
        // easy backtracking question
        int maxgood = 0;
        int n = statements.size();
        for(int mask = 0;mask<(1<<n);mask++){
            if(__builtin_popcount(mask)<=maxgood) continue; // only process if you get a better deal
            // this line I copied form others good line love it
            bool possible = true;
            for(int i=0;i<n;i++){
                if(mask & (1<<i)){
                    for(int j=0;j<n;j++){
                        if(statements[i][j]==0){
                            if((1<<j) & mask) possible = false;
                        }
                        if(statements[i][j]==1){
                            if(((1<<j) & mask)==0) possible = false;
                        }
                        if(!possible) break;
                    }
                }
                if(!possible) break;
            }
            if(possible) maxgood = max(maxgood,__builtin_popcount(mask));
        }
        return maxgood;
    }
};