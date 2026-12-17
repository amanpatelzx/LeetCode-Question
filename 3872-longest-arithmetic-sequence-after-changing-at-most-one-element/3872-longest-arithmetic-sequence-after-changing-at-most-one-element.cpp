class Solution {
public:
    int n;
    int dp[100003][2][2];
    int f(vector<int> &nums, int i, bool is_choosen, bool is_changed){
        if(i >= n) return 0;
        if(dp[i][is_choosen][is_changed] != -1) return dp[i][is_choosen][is_changed];
        int res = 0;
        if(is_choosen){
            if(is_changed){
                if(nums[i] - nums[i-1] != nums[i-1] - nums[i-2]) res = max(res , 0);
                else res = max(res , 1 + f(nums, i+1, 1, 1));
            }
            else{
                if(nums[i] - nums[i-1] == nums[i-1] - nums[i-2]) res = max(res , 1 + f(nums, i+1, 1, 0));
                else{
                    res = max(res, 1);
                    int x = 2*nums[i-1] - nums[i-2];
                    int diff = x - nums[i-1];
                    if(i+1 == n) res = max(res , 1);
                    else if(i+2 == n){
                        if(nums[i+1] - x == diff){
                            res = max(res , 2); 
                        }
                    }
                    else if(i+2 < n){
                        if(nums[i+1] - x == diff){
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
            res = max(res , f(nums, i+1, is_choosen, is_changed));
            if(i+1 == n) res = max(res , 1);
            if(i+2 == n) res = max(res , 2);
            if(i+3 == n) res = max(res , 3);
            if(i+3 < n){
                if(nums[i+2] - nums[i+1] != nums[i+1] - nums[i]){
                    res = max(res , 3 + f(nums, i+3 , 1, 1));
                }
                if((nums[i] + nums[i+2]) % 2 == 0){
                    int mid = (nums[i] + nums[i+2]) / 2;
                    int diff = mid - nums[i];
                    if(nums[i+3] - nums[i+2] == diff){
                        res = max(res , 4 + f(nums, i+4, 1, 1));
                    }
                }
            }
            if(i+1 < n){
                res = max(res , 2 + f(nums, i+2, 1, 0));
            }
        }
        return dp[i][is_choosen][is_changed] = res;;
    }
    int longestArithmetic(vector<int>& nums) {
        n = nums.size();
        memset(dp, -1, sizeof(dp));
        return f(nums, 0, 0 , 0);
    }
};