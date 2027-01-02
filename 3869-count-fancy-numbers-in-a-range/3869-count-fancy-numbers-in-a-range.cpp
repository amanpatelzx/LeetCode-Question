class Solution {
public:
//20*10*100*10
    #define ll long long
    ll dp[17][11][16*9][2][2][3][2][2];
    ll dp1[16*9];
    bool is_good(ll n){
        if(dp1[n] != -1) return dp1[n];
        string s = to_string(n);
        int N = s.size();
        bool ok = 1;
        for(int i = 1; i < N; i++){
            if(s[i] >= s[i-1]){
                ok = 0;
                break;
            }
        }
        if(ok) return dp1[n] = true;
        ok = 1;
        for(int i = 1; i < N; i++){
            if(s[i] <= s[i-1]){
                ok = 0;
                break;
            }
        }
        if(ok) return dp1[n] = true;
        return dp1[n] = false;
    }
    ll f(string &a, string &b, int idx, int last , int sum , int zero, int is_true, int dir, int tlow, int thigh){
        if(idx >= (int)a.size()){
            if(is_true) return 1;
            return is_good(sum);
        }
        if(dp[idx][last+1][sum][zero][is_true][dir][tlow][thigh] != -1) return dp[idx][last+1][sum][zero][is_true][dir][tlow][thigh];
        int l = 0, h = 9;
        if(tlow) l = a[idx] - '0';
        if(thigh) h = b[idx] - '0';
        ll res = 0;
        for(int dig = l; dig <= h; dig++){
            int ntlow = 0, nthigh = 0;
            if(tlow && dig == l) ntlow = 1;
            if(thigh && dig == h) nthigh = 1;

            if(!zero && dig == 0){
                res += f(a, b, idx+1, last, sum, zero, is_true, dir, ntlow, nthigh);
                continue;
            }
            else if(dig != 0 && last == -1){
                res += f(a, b, idx+1, dig, dig, 1, 1, dir ,ntlow, nthigh);
                continue;
            }
            else{
                int ndir = dir;
                int nis_true = is_true;
                if(is_true){
                    if(dir == 0){
                        if(last < dig){
                            res += f(a, b, idx+1, dig, sum+dig, 1, 1, 2, ntlow, nthigh);
                        }
                        else if(last > dig){
                            res += f(a, b, idx+1, dig, sum+dig, 1, 1, 1, ntlow, nthigh);
                        }
                        else res += f(a, b, idx+1, dig, sum+dig, 1, 0, 1, ntlow, nthigh);
                    }
                    else if(dir == 1){
                        if(last > dig) res += f(a, b, idx+1, dig, sum+dig, 1, 1, 1, ntlow, nthigh);
                        else res += f(a, b, idx+1, dig, sum+dig, 1, 0, 1, ntlow, nthigh);
                    }
                    else if(dir == 2){
                        if(last < dig) res += f(a, b, idx+1, dig, sum+dig, 1, 1, 2, ntlow, nthigh);
                        else res += f(a, b, idx+1, dig, sum+dig, 1, 0, 1, ntlow, nthigh);
                    }
                }
                else res += f(a, b, idx+1, dig, sum+dig, 1, 0, 1, ntlow, nthigh);
            }
        }
        return dp[idx][last+1][sum][zero][is_true][dir][tlow][thigh] = res;
    }
    long long countFancy(long long l, long long r) {
        string a = to_string(l);
        string b = to_string(r);
        int diff = (int)(b.size()) - (int)a.size();
        a = string(diff, '0') + a;
        memset(dp, -1, sizeof(dp));
        memset(dp1, -1, sizeof(dp1));
        return f(a, b, 0, -1, 0, 0, 1, 0, 1, 1);
    }
};