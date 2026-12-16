class Solution {
public:
    int n;
    int dp[100003][2][2];
    int f(vector<int> &nums, int i , bool ok, bool ok1){
        if(i >= n) return 0;
        if(dp[i][ok][ok1] != -1) return dp[i][ok][ok1];
        int res = 0;
        if(ok){
            if(nums[i] < nums[i-1]){
                if(ok1) res = 0;
                else{
                    if(i+1 < n){
                        if(nums[i+1] < nums[i-1]) res = 1;
                        else res = max(res, 2 + f(nums, i+2, ok, 1));
                    }
                    else if(i == n-1) res = 1;
                }
            }
            else{
                res = max(res, 1 + f(nums, i+1, ok, ok1));
                if(i+1 < n && !ok1){
                    if(nums[i+1] < nums[i-1]) res = max(res, 1);
                    else res = max(res, 2 + f(nums, i+2, ok, 1));
                }
            }
    
        }
        else{
            res = max(res, 1 + f(nums, i+1 , 1, ok1));
            if(i+1 < n){
                res = max(res, 2 + f(nums, i+2, 1, 1));
            }
            res = max(res, f(nums, i+1, ok, ok1));
        }

        return dp[i][ok][ok1] = res;
    }
    int longestSubarray(vector<int>& nums) {
        n = nums.size();
        memset(dp, -1, sizeof(dp));
        return f(nums, 0, 0, 0);
    }
};