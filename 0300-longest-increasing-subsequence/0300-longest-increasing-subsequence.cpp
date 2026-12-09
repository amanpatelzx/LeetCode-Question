class Solution {
public:
    int dp[2502][2502];
    int f(vector<int> &nums, int i, int j){
        int n = nums.size();
        if(i >= n) return 0;
        if(dp[i][j+1] != -1) return dp[i][j+1];
        int res = 0;
        res = f(nums, i+1, j);
        if(j == -1){
            res = max(res , 1 + f(nums, i+1, i));
        }
        else if(nums[i] > nums[j]){
            res = max(res , 1 + f(nums, i+1, i));
        }
        return dp[i][j+1] = res;
    }
    int lengthOfLIS(vector<int>& nums) {
        memset(dp, -1, sizeof(dp));
        return f(nums, 0, -1);
    }
};