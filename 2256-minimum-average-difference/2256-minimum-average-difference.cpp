class Solution {
public:
    #define ll long long
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        //vector<ll> suff(n);

        // for(int i = 0; i < n; i++){
        //     if(i == 0) pref[i] = nums[i];
        //     else pref[i] = pref[i-1] + nums[i];
        // }

        // for(int i = n-1; i >= 0; i--){
        //     if(i == n-1) suff[i] = nums[i];
        //     else suff[i] = suff[i+1] + nums[i];
        // }

        ll total = 0;
        for(auto &ele : nums) total += ele;
        ll res = 1e9;
        int idx = 0;
        ll leftSum = 0;
        for(int i = 0; i < n; i++){
            leftSum += nums[i];
            ll left = leftSum/(i+1);
            ll right = 0;
            if(i != n-1){
                right = (total - leftSum)/(n-i-1);
            }
            //cout<<left<<" "<<right<<"\n";
            if(abs(left-right) < res){
                idx = i;
                res = abs(left - right);
            }
        }
        return idx;
    }
};