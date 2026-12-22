class Solution {
public:
    int f(string &s, int i, int k , unordered_set<char> &st){
        if(i >= s.size()){
            if(st.size() == k+1) return 1;
            else return 0;
        }
        if(st.size() == k+1) return s.size() - i + 1;
        int res = 123;
        res = min(res, 1 + f(s, i+1, k, st));
        if(st.count(s[i])){
            res = min(res, f(s, i+1, k, st));
        }
        else{
            st.insert(s[i]);
            res = min(res, f(s, i+1, k, st));
            st.erase(s[i]);
        }
        return res;
    } 
    int minDeletion(string s, int k) {
        unordered_set<char> st;
        return f(s, 0, k, st);
    }
};