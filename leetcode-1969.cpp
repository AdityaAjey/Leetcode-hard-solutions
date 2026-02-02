#include<bits/stdc++.h>
using namespace std;
class Solution {
    const int mod = 1e9+7;
    int power(long long base , long long exp){
        long long res = 1;
        while(exp){
            if(exp%2){
                res = (res*base)%mod;
                exp--;
            }
            else{
                base = (base*base)%mod;
                exp/=2;
            }
        }
        return res%mod;
    }
    // the main learning was using euler's theorem and knowing that 1<<p will be int and so overflow but 1LL<<p will not overflow
    // also exp should be remainder with mod-1
public:
    int minNonZeroProduct(int p) {
        long long maxval = (1LL<<p) - 1;
        long long base = (maxval-1);
        long long exp = (maxval/2)%(mod-1); // euler's theorem
        return (power(base%mod,exp) * (maxval%mod)) % mod;
    }
};