class Solution {
public:
    #define ll long long
    long long appealSum(string s) {
        int n = s.size();
        map<char, vector<int>> mp;
        for(int i = 0; i < n; i++){
            mp[s[i]].push_back(i);
        }
        vector<ll> pref(n);
        set<char> st;
        for(int i = 0; i < n; i++){
            st.insert(s[i]);
            if(i == 0){
                pref[i] = st.size();
            }
            else{
                pref[i] = pref[i-1] + st.size();
            }
        }
        ll res = 0;
        st.clear();
        for(int i = 0; i < n; i++){

            ll last = 0;
            if(i-1 >= 0) last = pref[i-1];
            ll curr = pref.back() - last;
            ll cnt = 0;
            int m = 0;
            for(auto &ele : st){
                auto &v = mp[ele];
                m = v.size();
                auto it = upper_bound(v.begin(), v.end(), i-1);
                if(it == v.end()){
                    cnt += n - i;
                }
                else{
                    cnt += *it - i;
                }
            }
            res += (curr - cnt);
            st.insert(s[i]);
        }
        return res;

    }
};