class Solution {
public:
    int n;
    #define ll long long
    ll M = 1e9 + 7;
    ll dp[23][230][2][2];
    ll f(string &a, string &b, int &min_sum, int &max_sum, int i, int currSum, bool tlow, bool thigh){
        if(i >= n){
            if(currSum >= min_sum && currSum <= max_sum) return 1;
            else return 0;
        }
        if(dp[i][currSum][tlow][thigh] != -1) return dp[i][currSum][tlow][thigh]; 
        int l = 0, r = 9;
        if(tlow) l = a[i] - '0';
        if(thigh) r = b[i] - '0';
        ll res = 0;
        for(int dig = l; dig <= r; dig++){
            bool ntlow = 0, nthigh = 0;
            if(tlow && dig == l) ntlow = 1;
            if(thigh && dig == r) nthigh = 1;

            res = (res + f(a, b, min_sum, max_sum , i+1, currSum + dig, ntlow, nthigh)) % M;
        }
        return dp[i][currSum][tlow][thigh] = res;

    }
    int count(string num1, string num2, int min_sum, int max_sum) {
        n = num2.size();
        int diff = n - num1.size();
        num1 = string(diff, '0') + num1;
        memset(dp, -1, sizeof(dp));
        return f(num1, num2, min_sum, max_sum, 0, 0, 1, 1);
    }
};