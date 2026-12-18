class Solution {
public:
    #define ll long long 
    int n;
    int K;
    vector<ll> pref;
    vector<ll> Cost;
    ll maxi = 1e16;
    ll dp[1002];
    ll f(int i){
        if(i >= n){
            return 0;
        }
        if(dp[i] != -1 )return dp[i];
        ll res = maxi;
        for(int j = i; j < n; j++){
            ll P = pref[j];
            ll last1 = 0;
            if(i > 0) last1 = Cost[i-1];
            ll C = Cost[j] - last1;
            ll ans = P*C + K * (Cost[n-1] - last1);
            res = min(res , ans + f(j+1));
        }
        return dp[i] = res;
    }

    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        n = nums.size();
        K = k;
        for(int i = 0; i < n; i++){
            if(i == 0){
                pref.push_back(nums[i]);
            }
            else{
                pref.push_back(nums[i] + pref.back());
            }
        }
        for(int i = 0; i < n; i++){
            if(i == 0) Cost.push_back(cost[i]);
            else Cost.push_back(cost[i] + Cost.back());
        }
        memset(dp, -1, sizeof(dp));
        return f(0);
    }
};