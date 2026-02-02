#include <bits/stdc++.h>
using namespace std;
// the idea that we just need nodes of same parity and then using sets so that we can iterate efficiently was goated
class Solution {
public:
    int minOperations(string s, int k) {
        int n = s.size();
        int z = count(s.begin(), s.end(), '0');
        if (z == 0) return 0;

        vector<int> d(n+1, -1);
        deque<int> q;
        d[z] = 0;
        q.push_back(z);

        // Two sets for even/odd states
        set<int> u[2];
        for (int i = 0; i <= n; i++) {
            if (i == z) continue;
            u[i % 2].insert(i);
        }

        while (!q.empty()) {
            int c = q.front();
            q.pop_front();

            int p = (c + k) % 2;
            int hi = min(k, c);
            int lo = max(1, k - (n - c));

            int l = c + k - 2 * hi;
            int r = c + k - 2 * lo;

            // extract all in [l, r]
            auto it = u[p].lower_bound(l);
            vector<int> rem;
            while (it != u[p].end() && *it <= r) {
                rem.push_back(*it);
                ++it;
            }

            for (int v : rem) {
                u[p].erase(v);
                d[v] = d[c] + 1;
                if (v == 0) return d[v];
                q.push_back(v);
            }
        }
        return -1;
    }
};


#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minOperations(string s, int k) {
        int n = (int)s.size();
        long long z = 0;
        for (char c : s) if (c == '0') ++z;
        if (z == 0) return 0;            // already all '1'
        long long a = n - z;            // number of initial '1's
        long long b = z;                // number of initial '0's

        for (long long m = 1; m <= n; ++m) {
            long long total = m * 1LL * k;
            if (total < z) continue;                // need at least z total selections
            if ((total - z) % 2 != 0) continue;     // parity must match
            long long T = (total - z) / 2;          // required sum of the y_i's

            long long u_for_one = m / 2;            // floor(m/2) for r_i = 0
            long long u_for_zero = (m - 1) / 2;     // floor((m-1)/2) for r_i = 1 (m>=1 here)
            long long sum_u = a * u_for_one + b * u_for_zero;

            if (sum_u >= T) return (int)m;         // feasible
        }
        return -1; // no feasible m found
    }
};