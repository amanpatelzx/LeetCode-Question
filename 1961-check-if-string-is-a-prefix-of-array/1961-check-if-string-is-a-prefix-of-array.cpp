class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string tt;
        for(auto &ele : words){
            tt += ele;
            if(tt == s) return true;
        }
        return false;
    }
};