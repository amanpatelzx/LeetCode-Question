class Solution {
public:
    int secondHighest(string s) {
        set<int> st;
        for(auto &ele : s){
            if(ele >= '0' && ele <= '9') st.insert(ele - '0');
        }
        if(!st.empty()) st.erase(*st.rbegin());
        if(st.size() == 0) return -1;
        return *st.rbegin();
    }
};