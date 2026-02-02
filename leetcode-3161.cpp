#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<bool> getResults(vector<vector<int>>& queries) {
        vector<bool> ans;
        int q = queries.size();
        vector<int> bar;
        map<int, pair<int,int>> mp;
        set<pair<int,int>> s;
        set<pair<int,int>>::iterator it;

        bar.push_back(0);
        bar.push_back(50001);
        for(int i=0; i<q; i++){
            if(queries[i][0] == 1){
                bar.push_back(queries[i][1]);
            }
        }
        
        sort(bar.begin(), bar.end());
        int bar_sz = bar.size();

        mp[bar[0]] = {bar[0], bar[1]};
        for(int i=1; i<bar_sz-1; i++){
            mp[bar[i]] = {bar[i-1], bar[i+1]};
        }
        mp[bar[bar_sz-1]] = {bar[bar_sz-2], 0};
        
        
        for(int i=0; i<bar.size()-1; i++){
            s.insert({bar[i+1]-bar[i], bar[i]});
        }
        s.insert({0,bar[bar_sz-1]});
        

        for(int i=q-1; i>=0; i--){
            if(queries[i][0] == 1){
                int x = queries[i][1];
                int x_f = mp[x].first;
                int x_l = mp[x].second;
                
                s.erase({x-x_f, x_f});
                s.erase({x_l-x, x});
                mp[x_f].second = x_l;
                mp[x_l].first = x_f;
                s.insert({x_l-x_f, x_f});
            }
            else{
                int x = queries[i][1];
                int y = queries[i][2];
                if(y>x){
                    ans.push_back(false);
                    continue;
                }
                
                it = s.lower_bound({y,0});
                bool can = false;
                for (it; it!=s.end(); it++){
                    if(y + it->second <= x){       
                        can = true;
                        break;
                    }
                }     
                ans.push_back(can);         
            }
        }
         
        reverse(ans.begin(), ans.end());
        return ans;
    }
};

class Solution {
public:
  std::vector<bool> getResults(const std::vector<std::vector<int>>& queries) {
    std::vector<bool> results;
    std::map<int, int> blocks{{0, 0}}; // [position] => max segment ending at position

    for (const auto& query : queries) {
      const int type = query[0];
      const int position = query[1];
      const int required = query.size() > 2 ? query[2] : 0;

      switch (type) {
        case 1: {
          const auto [insert, inserted] = blocks.insert({position, 0});
          assert(inserted);

          const auto before = std::prev(insert);
          int span = insert->second = std::max(before->second, position - before->first);
          int last = insert->first;

          for (auto next = std::next(insert); next != blocks.end(); ++next) {
            const int gap = std::max(span, next->first - last);
            if (gap == next->second)
              break;
            span = next->second = gap;
            last = next->first;
          }
          break;
        }

        case 2: {
          const auto before = std::prev(blocks.upper_bound(position));
          const int gap = position - before->first;
          results.push_back(required <= before->second or required <= gap);
          break;
        }
      }
    }

    return results;
  }
};