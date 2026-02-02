#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

class Solution {
public:
    int maxWalls(vector<int>& robots, vector<int>& distance, vector<int>& walls) {
        int N = robots.size();
        vector<pair<int, int>> A;
        for (int i = 0; i < N; ++i) {
            A.push_back({robots[i], distance[i]});
        }
        sort(A.begin(), A.end());
        sort(walls.begin(), walls.end());

        auto count = [&](int L, int R) -> int {
            if (L > R) return 0;
            return upper_bound(walls.begin(), walls.end(), R) -
                   lower_bound(walls.begin(), walls.end(), L);
        };

        int avail = 0;
        int used = count(A[0].first - A[0].second, A[0].first - 1);
        A.push_back({INT_MAX, 0});

        for (int i = 0; i < N; ++i) {
            int l = A[i].first;
            int dl = A[i].second;
            int r = A[i + 1].first;
            int dr = A[i + 1].second;

            int l1 = l + 1;
            int r1 = min(l + dl, r - 1);
            int l2 = max(r - dr, l + 1);
            int r2 = r - 1;

            int left = count(l1, r1);
            int right = count(l2, r2);
            int both = left + right - count(max(l1, l2), min(r1, r2));
            /* The state we need to maintain is:
            avail : the answer where the leftmost robot hasn't shot yet
            used : the answer where the leftmost robot has already shot (to the left).
            */
            int navail = max(avail + left, used);
            int nused = max(avail + both, used + right);
            avail = navail;
            used = nused;
        }

        // Add any walls directly at robot positions (unique)
        vector<int> unique_positions;
        for (auto& p : A) {
            unique_positions.push_back(p.first);
        }
        sort(unique_positions.begin(), unique_positions.end());
        unique_positions.erase(unique(unique_positions.begin(), unique_positions.end()), unique_positions.end());

        for (int x : unique_positions) {
            used += count(x, x);
        }

        return used;
    }
};
