class Solution {
public:
    int N;
    int maxi = 1e8;
    int dp[100040][2][2];
    int f(string &hamsters,int i, int ok, int ok1){
        if(i >= N){
            if(!ok1) return 0;
            else return maxi;
        }
        if(dp[i][ok][ok1] != -1) return dp[i][ok][ok1];
        int res = maxi;
        
        if(ok1){
            if(hamsters[i] == 'H') return maxi;
            else{
                res = min(res, 1 + f(hamsters, i+1 , 1, 0));
            }
        }
        else if(!ok){
            if(hamsters[i] == 'H'){
                res = min(res, f(hamsters, i+1 , 0, 1));
            }
            else{
                res = min(res, f(hamsters, i+1 , 0, 0));
                res = min(res, 1 + f(hamsters, i+1 , 1, 0));
            }
        }
        else if(ok){
            if(hamsters[i] == 'H'){
                res = min(res, f(hamsters, i+1 , 0, 0));
            }
            else{
                res = min(res, f(hamsters, i+1 , 0, 0));
                res = min(res, 1 + f(hamsters, i+1 , 1, 0));
            }
        }

        return dp[i][ok][ok1] = res;
    }
    int minimumBuckets(string hamsters) {
        N = hamsters.size();
        memset(dp, -1, sizeof(dp));
        int ans = f(hamsters, 0, 0, 0);
        return ans >= 1e6 ? -1 : ans;
    }
};