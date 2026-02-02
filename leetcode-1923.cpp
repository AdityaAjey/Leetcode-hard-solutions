#include <bits/stdc++.h>
using namespace std;
class Solution {
private:
    static constexpr long long BASE = 133331LL; // a big prime number
    vector<long long> prefixHash;
    vector<long long> basePowers;
    vector<vector<int>> paths;
    unordered_map<long long, int> hashCount;
    unordered_map<long long, int> lastPathIdx;

public:
    int longestCommonSubpath(int n, vector<vector<int>>& paths) {
        this->paths = paths;

        int minLen = INT_MAX, maxLen = 0;
        for (auto& path : paths) {
            minLen = min(minLen, (int)path.size());
            maxLen = max(maxLen, (int)path.size());
        }

        prefixHash.resize(maxLen + 1);
        basePowers.resize(maxLen + 1);

        // Binary search with standard template
        int left = 0, right = minLen;
        int firstTrueIndex = 0;

        while (left <= right) {
            int mid = left + (right - left) / 2;

            if (feasible(mid)) {
                firstTrueIndex = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        return firstTrueIndex;
    }

private:
    bool feasible(int length) {
        if (length == 0) return true;

        hashCount.clear();
        lastPathIdx.clear();
        basePowers[0] = 1;

        for (int pathIdx = 0; pathIdx < paths.size(); pathIdx++) {
            auto& path = paths[pathIdx];

            for (int i = 1; i <= path.size(); i++) {
                basePowers[i] = basePowers[i - 1] * BASE;
                prefixHash[i] = prefixHash[i - 1] * BASE + path[i - 1];
            }

            for (int end = length; end <= path.size(); end++) {
                int start = end - length + 1;
                long long hash = prefixHash[end] - prefixHash[start - 1] * basePowers[length];

                if (lastPathIdx.find(hash) == lastPathIdx.end() || lastPathIdx[hash] != pathIdx) {
                    lastPathIdx[hash] = pathIdx;
                    hashCount[hash]++;
                }
            }
        }

        int maxCount = 0;
        for (auto& [h, cnt] : hashCount) {
            maxCount = max(maxCount, cnt);
        }
        return maxCount == (int)paths.size();
    }
};