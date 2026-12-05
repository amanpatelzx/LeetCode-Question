class Solution {
public:
    string resultingString(string s) {
        int n = s.size();
        stack<char> st;
        auto is_true = [&](char a, char b){
            if(abs(a-b) == 1 || abs(a-b) == 25) return true;
            else return false;
        };
        for(auto &ele : s){
            if(st.empty()) st.push(ele);
            else{
                char prev = st.top();
                if(is_true(ele, prev)) st.pop();
                else{
                    st.push(ele);
                }
            }
        }
        string res;
        while(!st.empty()){
            res.push_back(st.top());
            st.pop();
        }
        reverse(res.begin(), res.end());
        return res;
    }
};