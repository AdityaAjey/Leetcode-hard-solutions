#include<bits/stdc++.h>
using namespace std;
class Solution {
    int n;
    vector<vector<int>> memo;

    int dfs(int i, int d, vector<int>& jobs) {
        if (d == 1)
            return *max_element(jobs.begin() + i, jobs.end());
        if (memo[i][d] != -1)
            return memo[i][d];

        int maxJob = 0, res = INT_MAX;
        for (int j = i; j <= n - d; ++j) {
            maxJob = max(maxJob, jobs[j]);
            res = min(res, maxJob + dfs(j + 1, d - 1, jobs));
        }
        return memo[i][d] = res;
    }

public:
    int minDifficulty(vector<int>& jobDifficulty, int d) {
        n = jobDifficulty.size();
        if (n < d) return -1; // Not enough jobs

        memo.assign(n, vector<int>(d + 1, -1));
        return dfs(0, d, jobDifficulty);
    }
};
// same logic but this code is faster why??

class Solution {
public:
    vector<vector<int>> memo;
    int minDifficulty(vector<int>& jd, int day) {
        // min 1 job a day
        int n = jd.size();
        memo.resize(day + 1, vector<int>(n, -1));
        if (n < day) return -1;
        return dfs(jd, day, n - 1);
    }

    int dfs(vector<int>& jd, int day, int i) {
        if (i < 0) {
            return day == 0 ? 0 : 1e9;
        }

        if (day <= 0) return 1e9;

        if (memo[day][i] != -1) return memo[day][i];
        int diff = 0, res = 1e9;
        for (int j = i; j >= day - 1; j--) {
            diff = max(jd[j], diff);
            res = min(res, diff + dfs(jd, day - 1, j - 1));
        }
        return memo[day][i] = res;
    }
};
