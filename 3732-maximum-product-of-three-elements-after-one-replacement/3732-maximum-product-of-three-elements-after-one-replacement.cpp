class Solution {
public:
    #define ll long long
    long long maxProduct(vector<int>& nums) {
        int n = nums.size();
        sort(nums.begin(), nums.end());

        ll res = 100000;
        
        int i = 0, j = n-1;
        int cnt = 0;
        while(cnt < 2){
            if(abs(nums[i]) > abs(nums[j])){
                res *= abs(nums[i]);
                i++;
                cnt++;
            }
            else{
                res *= abs(nums[j]);
                j--;
                cnt++;
            }
        }

        return res;
    }
};