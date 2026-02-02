#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long power(long long base, long long exp) {
        long long res = 1;
        long long mod = 1e9 + 7;
        base %= mod;
        while (exp > 0) {
            if (exp % 2 == 1) res = (res * base) % mod;
            base = (base * base) % mod;
            exp /= 2;
        }
        return res;
    }
    long long modInverse(long long n) {
        long long mod = 1e9 + 7;
        return power(n, mod - 2);
    }    
    int xorAfterQueries(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();
        int q = queries.size();
        long long mod = 1e9 + 7;
        
        int threshold = sqrt(q);
        
        vector<vector<array<int, 3>>> small_k_queries(threshold + 1);
        vector<vector<int>> large_k_queries;

        for (const auto& query : queries) {
            if (query[2] <= threshold) {
                small_k_queries[query[2]].push_back({query[0], query[1], query[3]});
            } else {
                large_k_queries.push_back(query);
            }
        }

        for (int k = 1; k <= threshold; ++k) {
            if (small_k_queries[k].empty()) 
                continue;
            for (int j = 0; j < k; ++j) {
                int sub_n = (n - 1 - j) / k + 1;
                vector<long long> mult_diff(sub_n + 1, 1);
                
                for (const auto& query_parts : small_k_queries[k]) {
                    int l = query_parts[0], r = query_parts[1], v = query_parts[2];
                    if (l % k == j) {
                        int start_idx = (l - j) / k;
                        int end_idx = (r - j) / k;
                        mult_diff[start_idx] = (mult_diff[start_idx] * v) % mod;
                        if (end_idx + 1 < sub_n) {
                            mult_diff[end_idx + 1] = (mult_diff[end_idx + 1] * modInverse(v)) % mod;
                        }
                    }
                }
                
                long long current_multiplier = 1;
                for (int m = 0; m < sub_n; ++m) {
                    current_multiplier = (current_multiplier * mult_diff[m]) % mod;
                    if (current_multiplier != 1) {
                         nums[j + m * k] = (static_cast<long long>(nums[j + m * k]) * current_multiplier) % mod;
                    }
                }
            }
        }

        for (const auto& query : large_k_queries) {
            int l = query[0], r = query[1], k = query[2], v = query[3];
            for (int i = l; i <= r; i += k) {
                nums[i] = (static_cast<long long>(nums[i]) * v) % mod;
            }
        }

        int xor_result = 0;
        for (int num : nums) {
            xor_result ^= num;
        }
        return xor_result;
    }
};






