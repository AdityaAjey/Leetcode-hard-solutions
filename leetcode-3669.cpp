#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    void fin(vector<int> &divs, int &n, int k, vector<int>x0, long long prod, int &curr, vector<int> &mini, int lastindex){
        if (k==0){
            if (prod==n && x0.back()-x0.front()<curr){
                curr=x0.back()-x0.front();
                mini=x0;
            }
            return;
        }
        for (int i=lastindex;i<divs.size();i++){
            if (n%(prod*divs[i])==0){
                if (x0.size()>1){
                    if (x0.back()-x0.front()>curr){return;}
                }
                x0.push_back(divs[i]);
                fin(divs,n,k-1,x0,prod*divs[i],curr,mini,i);
                x0.pop_back();
            }
        }
    }
    vector<int>findans(vector<int> &divs, int &n, int &k){
        vector<int>mini;
        int curr=INT_MAX;
        fin(divs,n,k,{},1,curr,mini,0);
        return mini;
    }
    vector<int> minDifference(int n, int k) {
        vector<int>divs;
        for (int i=1;i*i<=n;i++){if (n%i==0){divs.push_back(i); if (i!=n/i){divs.push_back(n/i);}}}
        sort(divs.begin(),divs.end());
        return findans(divs,n,k);
    }
};