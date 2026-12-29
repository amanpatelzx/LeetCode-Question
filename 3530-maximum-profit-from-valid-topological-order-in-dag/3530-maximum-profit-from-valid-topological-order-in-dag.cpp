class Solution {
public:
    #define ll long long
    vector<vector<int>> g;
    vector<int> indeg;
    vector<ll> dp;
    ll f(int n, int mask, vector<int> &score){
        if(__builtin_popcount(mask) == n) return 0;
        int idx = __builtin_popcount(mask) + 1;
        if(dp[mask] != -1) return dp[mask];
        ll res = 0;
        for(int i = 0; i < n; i++){
            if((mask & (1 << i))) continue;
            if(indeg[i] > 0) continue;

            for(auto &ele : g[i]){
                indeg[ele]--;
            }
            int newMask = mask;
            newMask = (newMask | (1 << i));
            res = max(res, 1LL*score[i]*idx + f(n, newMask, score));
            for(auto &ele : g[i]){
                indeg[ele]++;
            }
        }
        return dp[mask] = res;
    }

    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        g.resize(n+1);
        indeg.resize(n+1, 0);
        int limit = (1 << n);
        dp.assign(limit+3, - 1);
        //memset(dp, -1, sizeof(dp));
        for(auto &ele : edges){
            g[ele[0]].push_back(ele[1]);
            indeg[ele[1]]++;
        }
        return f(n, 0, score);
    }
};