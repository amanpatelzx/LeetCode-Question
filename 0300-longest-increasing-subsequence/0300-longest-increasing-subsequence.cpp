class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        int dp[2502];
        memset(dp, 0, sizeof(dp));
        int ans = 0;
        for(int i = 0; i < n; i++){
            int curr = 1;
            for(int j = 0; j < i; j++){
                if(nums[j] < nums[i]){
                    curr = max(curr, 1 + dp[j]);
                }
            }
            dp[i] = curr;
            ans = max(ans, curr);
        }
        return ans;
    }
};