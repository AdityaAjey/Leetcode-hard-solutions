#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int numSubmatrixSumTarget(vector<vector<int>>& matrix, int target) {
        int m = matrix.size(), n = matrix[0].size();
        int count = 0;

        // Precompute prefix sums for each row
        for (int i = 0; i < m; ++i) {
            for (int j = 1; j < n; ++j) {
                matrix[i][j] += matrix[i][j - 1];
            }
        }

        // Fix left and right columns
        for (int left = 0; left < n; ++left) {
            for (int right = left; right < n; ++right) {
                unordered_map<int, int> sumFreq;
                sumFreq[0] = 1;
                int currSum = 0;

                for (int row = 0; row < m; ++row) {
                    int rowSum = matrix[row][right];
                    if (left > 0) rowSum -= matrix[row][left - 1];

                    currSum += rowSum;

                    if (sumFreq.count(currSum - target)) {
                        count += sumFreq[currSum - target];
                    }

                    sumFreq[currSum]++;
                }
            }
        }

        return count;
    }
};
// the complexity of below code is higher but it works faster

class Solution {
public:
    int numSubmatrixSumTarget(vector<vector<int>>& matrix, int target) {
        int n=matrix.size() ,m=matrix[0].size();
        int ctr = 0;
        int prefix[105][105]={0};
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                prefix[i+1][j+1]=matrix[i][j]+prefix[i][j+1]+prefix[i+1][j]-prefix[i][j];
            }
        }
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                for(int l=0;l<=i;l++){
                    for(int k=0;k<=j;k++){
                        int sum = prefix[i+1][j+1]-prefix[l][j+1]-prefix[i+1][k]+prefix[l][k];
                        if(sum==target)
                            ctr++;
                    }
                }
            }
        }
        return ctr;
    }
};