class Solution {
public:
    #define ll long long
    string change(string s, int b) {
        int start = 0;
        while(start < (int)s.size() - 1 && s[start] == '0') start++;
        s = s.substr(start);

        if(s == "0") return (b == 1) ? "" : "0";
        if(b == 10) return s;

        string ans = "";
        while(s != "0"){
            string q = "";
            int rem = 0;
            for(char c : s){
                int cur = rem * 10 + (c - '0');
                int d = cur / b;
                rem = cur % b;
                if(!q.empty() || d != 0) q += (char)('0' + d);
            }
            ans += (char)('0' + rem);
            s = q.empty() ? "0" : q;
        }
        reverse(ans.begin(), ans.end());
        return ans;
    }
    ll dp[403][10][2][2];
    ll M = 1e9 + 7;
    ll f(string &a, string &b, int i, int last, bool tlow, bool thigh, int base){
        if(i >= (int)a.size()) return 1;
        if(dp[i][last][tlow][thigh] != -1) return dp[i][last][tlow][thigh];
        int l = 0, r = base-1;
        if(tlow) l = a[i] - '0';
        if(thigh) r = b[i] - '0';
        ll res = 0;
        for(int dig = l; dig <= r; dig++){
            bool ntlow = 0;
            if(tlow && dig == (a[i] - '0')) ntlow = 1;
            bool nthigh = 0;
            if(thigh && dig == (b[i] - '0')) nthigh = 1;
            //int curr = dig;
            if(dig >= last){
                res = (res + f(a, b, i+1, dig, ntlow, nthigh, base)) % M;
            }
        }
        return dp[i][last][tlow][thigh] = res;
    }
    int countNumbers(string l, string r, int b1) {
        string a = change(l, b1);
        string b = change(r, b1);
        memset(dp, -1, sizeof(dp));
        int n = b.size();
        string before((n-(int)a.size()) ,'0');
        a = before + a;
        //cout<<a<<" "<<b<<"\n";
        return f(a, b, 0, 0, 1, 1, b1);
    }
};