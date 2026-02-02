#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
        int longestAlternating(vector<int>& A) {
        int n = A.size();
        auto cmp = [](int a, int b) {
            return (a > b) - (a < b);
        };
        vector<int> l(n, 1);
        for (int i = 1; i < n; i++) {
            int d = cmp(A[i], A[i - 1]);
            if (d != 0) {
                if (i > 1 && cmp(A[i - 1], A[i - 2]) == -d) l[i] = l[i - 1] + 1;
                else l[i] = 2;
            }
        }
        vector<int> r(n, 1);
        for (int i = n - 2; i >= 0; i--) {
            int d = cmp(A[i + 1], A[i]);
            if (d != 0) {
                if (i < n - 2 && cmp(A[i + 2], A[i + 1]) == -d) r[i] = r[i + 1] + 1;
                else r[i] = 2;
            }
        }
        int res = 0;
        for (int i = 0; i < n; i++) res = max(res, l[i]);
        for (int i = 1; i < n - 1; i++) {
            int d = cmp(A[i + 1], A[i - 1]);
            if (d != 0) {
                int L = (i > 1 && cmp(A[i - 1], A[i - 2]) == -d) ? l[i - 1] : 1;
                int R = (i < n - 2 && cmp(A[i + 2], A[i + 1]) == -d) ? r[i + 1] : 1;
                res = max(res, L + R);
            }
        }
        return res;
    }
};