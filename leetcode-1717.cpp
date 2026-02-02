#include <bits/stdc++.h>
using namespace std;
class Solution {
    string remove(string s, string target){
        stack<char> st;
        for(char x:s){
            if(!st.empty() && st.top()==target[0] && target[1]==x){
                st.pop();
            }
            else st.push(x);
        }
        string res = "";
        while(!st.empty()){
            res = st.top()+res;
            st.pop();
        }
        return res;
    }
public:
    int maximumGain(string s, int x, int y) {
        string high = x>y? "ab" : "ba";
        string low = x>y? "ba" : "ab";
        int score = 0;
        string temp = remove(s,high);
        score += max(x,y)*(s.length()-temp.length());
        score /= 2;
        string temp2 = remove(temp,low);
        score += (min(x,y)*(temp.length()-temp2.length()))/2;
        return score;
    }
};
// mle given now let's do better

class Solution {
    string remove(const string& s, const string& target) {
        stack<char> st;
        for (char c : s) {
            if (!st.empty() && st.top() == target[0] && c == target[1]) {
                st.pop();
            } else {
                st.push(c);
            }
        }

        string res(st.size(), ' ');
        for (int i = st.size() - 1; i >= 0; --i) {
            res[i] = st.top();
            st.pop();
        }
        return res;
    }

public:
    int maximumGain(string s, int x, int y) {
        string first = x > y ? "ab" : "ba";
        string second = x > y ? "ba" : "ab";

        int gain = 0;
        string afterFirst = remove(s, first);
        gain += max(x, y) * ((int)s.length() - (int)afterFirst.length()) / 2;

        string afterSecond = remove(afterFirst, second);
        gain += min(x, y) * ((int)afterFirst.length() - (int)afterSecond.length()) / 2;

        return gain;
    }
};

#include <bits/stdc++.h>
using namespace std;
class Solution {
    string remove(string s, string target){
        stack<char> st;
        for(char x:s){
            if(!st.empty() && st.top()==target[0] && target[1]==x){
                st.pop();
            }
            else st.push(x);
        }
        string res(st.size(), ' ');
        for (int i = st.size() - 1; i >= 0; --i) {
            res[i] = st.top();
            st.pop();
        } // better than the earlier code
        /*while(!st.empty()){
            res = st.top()+res;
            st.pop();
        }*/

        return res;
    }
public:
    int maximumGain(string s, int x, int y) {
        string high = x>y? "ab" : "ba";
        string low = x>y? "ba" : "ab";
        int score = 0;
        string temp = remove(s,high);
        score += max(x,y)*(s.length()-temp.length());
        score /= 2;
        s = temp;
        temp = remove(s,low);
        score += (min(x,y)*(s.length()-temp.length()))/2;
        return score;
    }
};

The original version builds res by prepending characters. Each time you do:

res = st.top() + res;
it creates a new string object by copying the entire existing res string and adding one new character in front.

So if your stack has N characters, you're doing:

1st prepend → copy 0 chars

2nd prepend → copy 1 char

3rd prepend → copy 2 chars

...

Nth prepend → copy N-1 chars

This adds up to O(N²) time and space, because each step reallocates memory and copies strings.

