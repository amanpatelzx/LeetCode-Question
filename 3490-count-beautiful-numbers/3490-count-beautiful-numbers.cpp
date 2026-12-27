class Solution {
public:
    int n;
    int dp[11][82][82][2][2];
    int f(string &a, string &b , int i, int sum, int prod, int target, bool tlow, bool thigh){
        if(sum > target) return 0;
        if(i >= n){
            if(sum == target && prod == 0) return 1;
            else return 0;
        }
        if(dp[i][sum][prod][tlow][thigh] != -1) return dp[i][sum][prod][tlow][thigh];
        int l = 0, r = 9;
        if(tlow) l = a[i] - '0';
        if(thigh) r = b[i] - '0';
        int res = 0;
        for(int dig = l; dig <= r; dig++){
            bool ntlow = 0;
            if(tlow && dig == l) ntlow = 1;
            bool nthigh = 0;
            if(thigh && dig == r) nthigh = 1;

            int p = (sum + dig == 0) ? (1 % target) : (prod * dig) % target;
            res += f(a, b, i+1, sum+dig, p , target, ntlow, nthigh);
        }
        return dp[i][sum][prod][tlow][thigh] = res;
    }
    int beautifulNumbers(int l, int r) {
        string a = to_string(l);
        string b = to_string(r);

        int diff = b.length() - a.length();
        a = string(diff, '0') + a;
        n = b.size();
        int ans = 0;
        for(int target = 1; target <= n * 9; target++){
            memset(dp, -1, sizeof(dp));
            ans += f(a, b, 0, 0, 1 % target, target, 1, 1);
        }
        return ans;
    }
};
