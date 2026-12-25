class Solution {
public:
    #define ll long long 
    vector<vector<int>> v;
    vector<int> arr;
    ll n;
    ll dp[50004][5];
    void merged(vector<int> &v, vector<int> &a){
        for(auto &ele : a){
            v.push_back(ele);
        }
    }
    ll f(ll i, ll cnt){
        if(i >= n) return 0;
        if(dp[i][cnt] != -1) return dp[i][cnt];
        ll res = 0;
        if(cnt < 4){
            auto it = upper_bound(arr.begin(), arr.end(), v[i][1]);
            ll idx = n;
            if(it != arr.end()) idx = it - arr.begin();
            res = max(res, v[i][2] + f(idx, cnt+1));
            res = max(res , f(i+1, cnt));
        }
        return dp[i][cnt] = res;
    }
    set<vector<int>> allPath;
    void get_path(ll i, ll cnt, vector<int> &res, ll ans){
        if(ans == 0){
            vector<int> tmp = res;
            sort(tmp.begin(), tmp.end());
            allPath.insert(tmp);
            return;
        }
        if(i >= n) return;
        if(cnt >= 4) return;
        if(cnt < 4){
            auto it = upper_bound(arr.begin(), arr.end(), v[i][1]);
            ll idx = n;
            if(it != arr.end()) idx = it - arr.begin();
            ll tt = v[i][2] + f(idx, cnt+1);
            if(tt == ans){
                res.push_back(v[i][3]);
                get_path(idx, cnt+1, res, ans - v[i][2]);
                res.pop_back();
            }
            get_path(i+1, cnt, res, ans);
        }
    }
    vector<int> maximumWeight(vector<vector<int>>& inter) {
        n = inter.size();
        memset(dp, -1, sizeof(dp));
        //sort(inter.begin(), inter.end());
        set<vector<int>> s;
        for(ll i = 0; i < n; i++){
            if(!s.count(inter[i])){
                v.push_back(inter[i]);
                v.back().push_back(i);
                s.insert(inter[i]);
            }
        }
        sort(v.begin(), v.end());
        n = v.size();
        for(ll i = 0; i < n; i++){
            arr.push_back(v[i][0]);
        }
        ll ans = f(0, 0);
        vector<int> res;
        get_path(0, 0, res, ans);
        sort(res.begin(), res.end());
        return *allPath.begin();
    }
};