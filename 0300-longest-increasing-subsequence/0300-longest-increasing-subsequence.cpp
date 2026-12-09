class Solution {
public:
    int dp[2502];
    int f(vector<int> &nums, int i){
        int n = nums.size();
        if(i < 0) return 0;
        if(dp[i] != -1) return dp[i];
        int res = 0;
        for(int j = 0; j < i; j++){
            if(nums[j] < nums[i]){
                res = max(res, 1 + f(nums, j));
            }
        }
        return dp[i] = res;
    }
    int lengthOfLIS(vector<int>& nums) {
        memset(dp, -1, sizeof(dp));
        int ans = 0;
        for(int i = 0; i < nums.size(); i++){
            ans = max(ans , 1 + f(nums, i));
        }
        return ans;
    }
};