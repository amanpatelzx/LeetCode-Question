class Solution {
public:
    int N;
    int M = 1e9 + 7;
    long long dp[1002][2];
    long long f(int i, int ok){
        if(i == N){
            if(ok) return 0;
            return 1;
        }
        if(i > N) return 0;
        if(dp[i][ok] != -1) return dp[i][ok];
        long long res = 0;
        if(!ok){
            res += f(i+1, 0) + f(i+2, 0) + f(i+1, 1) + f(i+1, 1);
        }
        else{
            res += f(i+1, 1) + f(i+2, 0);
        }

        return dp[i][ok] = res % M;
    }
    int numTilings(int n) {
        N = n;
        memset(dp, -1, sizeof(dp));
        return (int)f(0, 0);
    }
};