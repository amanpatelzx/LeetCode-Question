class Solution {
public:
    int dp[11][1 << 11][2][2][2];
    int f(string &a, string &b, int idx, int mask, bool zero, int tlow, int thigh){
        if(idx >= a.size()) return 1;
        if(dp[idx][mask][zero][tlow][thigh] != -1) return dp[idx][mask][zero][tlow][thigh];
        int l = 0, h = 9;
        if(tlow) l = a[idx] - '0';
        if(thigh) h = b[idx] - '0';
        int res = 0;
        for(int dig = l; dig <= h; dig++){
            int ntlow = 0;
            if(tlow && dig == l) ntlow = 1;
            int nthigh = 0;
            if(thigh && dig == h) nthigh = 1;
            int newMask = mask;
            if(dig == 0 && !zero){
                res += f(a, b, idx+1, newMask, 0, ntlow, nthigh);
                continue;
            }
            if((mask >> dig) & 1) continue;
            else{
                newMask = (mask | (1 << dig));
            }
            res += f(a, b, idx+1, newMask, 1, ntlow, nthigh);
        }
        return dp[idx][mask][zero][tlow][thigh] = res;
    }
    int countNumbersWithUniqueDigits(int n) {
        if( n == 0) return 1;
        int N = pow(10, n) - 1;
        memset(dp, -1, sizeof(dp));
        string b = to_string(N);
        string a(b.size(), '0');
        return f(a, b, 0, 0, 0, 1, 1);
    }
};