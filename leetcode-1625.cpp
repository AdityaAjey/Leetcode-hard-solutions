#include<bits/stdc++.h>
using namespace std;
class Solution {
    string ans;
    unordered_set<string> visited;
    int a,b;
    void dfs(string s){
        if(visited.find(s)!=visited.end()) return;
        visited.insert(s);
        ans = min(ans,s);
        string add = s;
        for(int i=1;i<s.size();i+=2){
            add[i] = '0' + (add[i]-'0'+a)%10;
        }
        dfs(add);
        for(int i=0;i<s.size();i++){
            add[(b+i)%s.size()] = s[i] ;
        }
        dfs(add);
        return;
    }
public:
    string findLexSmallestString(string s, int a, int b) {
        ans = s;
        this->a = a;
        this->b = b;
        dfs(s);
        return ans;
    }
};