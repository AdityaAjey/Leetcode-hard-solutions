#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumTeachings(int n, vector<vector<int>>& languages, vector<vector<int>>& friendships) {
        int m = languages.size();
        vector<vector<int>> friends(m);
        for(const auto& y:friendships){
            friends[y[0]-1].push_back(y[1]-1);
            friends[y[1]-1].push_back(y[0]-1);
        }
        vector<int> people(n,m);
        for(int i=0;i<m;i++){
            for(int x:languages[i]) people[x-1]--;
        }
        int index = 0;
        for(int i=1;i<n;i++) if(people[i]<people[index]) index = i;
        return index+1;
    }
};
// my approach does not solve the issue it finds language with most speakers
// I must address the problem is right way 
// find those friendships where they don't share any langauge 
// then make a set of such people these people need to be taught a common language
// find the langauge spoken by most in this set