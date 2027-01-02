class Solution {
public:
    #define ll long long
    ll dp[17][12][2][2][2];
    ll f(string &a, string &b, int idx, int k, int last, int zero,int tlow, int thigh){
        if(idx >= (int)a.size()) return 1;
        if(dp[idx][last+1][zero][tlow][thigh] != -1) return dp[idx][last+1][zero][tlow][thigh];
        int l = 0, h = 9;
        if(tlow) l = a[idx] - '0';
        if(thigh) h = b[idx] - '0';
        ll res = 0;
        for(int dig = l; dig <= h; dig++){
            int ntlow = 0, nthigh = 0;
            if(tlow && dig == l) ntlow = 1;
            if(thigh && dig == h) nthigh = 1;
            if(!zero && dig == 0){
                res += f(a, b, idx+1, k, last, 0, ntlow, nthigh);
                continue;
            }
            else if(last == -1){
                res += f(a, b, idx+1, k, dig, 1, ntlow, nthigh);
                continue;
            }
            else if(abs(last - dig) <= k){
                res += f(a, b, idx+1, k, dig, 1, ntlow, nthigh);
            }
        }
        return dp[idx][last+1][zero][tlow][thigh] = res;
    }
    long long goodIntegers(long long l, long long r, int k) {
        string a = to_string(l);
        string b = to_string(r);
        int diff = (int)b.size() - (int)a.size();
        a = string(diff, '0') + a;
        memset(dp, -1, sizeof(dp));
        return f(a, b, 0, k, -1, 0, 1, 1);
    }
};