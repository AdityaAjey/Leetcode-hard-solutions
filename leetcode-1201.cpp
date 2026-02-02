#include<bits/stdc++.h>
using namespace std;
// itna large constraints dekh ke man mein binary search aana chahiye tha
class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        int l=1,r=2e9;
        int res = r;
        long lcmab = (1L*a*b)/__gcd(a,b);
        long lcmac = (1L*a*c)/__gcd(a,c);
        long lcmbc = (1L*b*c)/__gcd(c,b);
        long lcmabc = (1L*lcmab*c)/__gcd(lcmab,1L*c); // these gcd and max functions need both arg of same type either both int or both long
        while(l<=r){
            long mid = l + (r-l)/2;
            long count = mid/a+mid/b+mid/c-mid/lcmab - mid/lcmbc - mid/lcmac + mid/lcmabc;
            if(count>=n){
                res = mid;
                r = mid-1;
            }
            else l = mid+1;
        }
        return res;
    }
};