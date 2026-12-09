class Solution {
public:
    #define ll long long
    #define F first
    #define S second
    #define pl pair<ll,ll>

    pl combine(pl &a, pl &b){
        if(a.F == b.F){
            return {a.F, a.S + b.S};
        }
        else{
            if(a.F > b.F) return a;
            else return b;
        }
    }
    int findNumberOfLIS(vector<int>& nums) {
        int n = nums.size();
        pl dp[n];
        ll ans = 0;
        for(int i = 0; i < n; i++){
            pl curr = {0,1};
            for(int j = 0; j < i; j++){
                if(nums[j] < nums[i]){
                    curr = combine(curr, dp[j]);
                }
            }
            curr.F++;
            dp[i] = curr;
            ans = max(ans, dp[i].F);
        }
        ll cnt = 0;
        for(int i = 0; i < n; i++){
            if(dp[i].F == ans){
                cnt += dp[i].S;
            }
        }
        return (int)cnt;
    }
};