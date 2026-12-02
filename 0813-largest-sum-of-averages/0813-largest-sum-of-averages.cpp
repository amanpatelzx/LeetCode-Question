class Solution {
public:
    vector<int> pref;
    int N;
    int K;
    double dp[102][102][102];
    double f(int curr, int last, int k){
        if(k == K) return -1e7;
        int prev = 0;
        if(last > 0) prev = pref[last-1];
        double sum = pref[curr] - prev;
        double ans = (sum / double(curr - last + 1));
        if(curr == N-1){
            return ans;
        }
        if(dp[curr][last][k] != -1.0) return dp[curr][last][k];
        double res = ans + f(curr+1, curr+1, k+1);
        res = max( res , f(curr+1, last, k));
        return dp[curr][last][k] = res;
    }
    double largestSumOfAverages(vector<int>& nums, int k) {
        int n = nums.size();
        N = n;
        K = k;
        for(int i = 0; i < n; i++){
            if(i == 0) pref.push_back(nums[i]);
            else pref.push_back(nums[i] + pref.back());
        }
        for(int i = 0; i < 102; i++){
            for(int j = 0; j < 102; j++){
                for(int t = 0; t < 102; t++){
                    dp[i][j][t] = -1.0;
                }
            }
        }
        return f(0, 0, 0);
    }
};