class Solution {
public:
    int n;
    int dp[100003][2][2];
    int f(vector<int> &nums, int i , bool ok, bool ok1){
        if(i >= n) return 0;
        if(dp[i][ok][ok1] != -1) return dp[i][ok][ok1];
        int res = 0;
        if(ok){
            if(ok1){
                if(nums[i] - nums[i-1] == nums[i-1] - nums[i-2]){
                    res = max(res , 1 + f(nums, i+1, ok, ok1));
                }
                else res = max(res, 0);
            }
            else{
                if(nums[i] - nums[i-1] == nums[i-1] - nums[i-2]){
                    res = max(res , 1 + f(nums, i+1, ok, ok1));
                }
                else{
                    int diff = nums[i-1] - nums[i-2];
                    int curr = diff + nums[i-1];
                    if(i+1 == n) res = max(res, 1);
                    if(i+2 == n){
                        if(nums[i+1] - curr == diff) res = max(res , 2);
                        else res = max(res , 1); 
                    }
                    if(i+2 < n){
                        if(nums[i+1] - curr == diff){
                            if(nums[i+2] - nums[i+1] == diff){
                                res = max(res , 3 + f(nums, i+3, 1, 1));
                            }
                            else{
                                res = max(res , 2);
                            }
                        }
                        else res = max(res , 1);
                    }

                }
            }
        }
        else{
            res = max(res , f(nums, i+1, ok , ok1));
            if(i+3 == n) res = max(res, 3);
            if(i+2 < n) res = max(res, 3 + f(nums, i+3, 1, 1));
            if(i+3 < n){
                if((nums[i] + nums[i+2]) % 2 == 0){
                    int mid = (nums[i] + nums[i+2]) / 2;
                    int diff = mid - nums[i];
                    if(nums[i+3] - nums[i+2] == diff){
                        res = max(res , 4 + f(nums, i+4, 1 , 1));
                    }
                }
            }
            if(i+2 < n){
                res = max(res , 2 + f(nums, i+2, 1, 0));
            }
        }
        return dp[i][ok][ok1] = res;
    }
    int longestArithmetic(vector<int>& nums) {
        n = nums.size();
        if(n == 1) return 1;
        if(n == 2) return 2;
        memset(dp, -1, sizeof(dp));
        return f(nums, 0, 0, 0);
    }
};