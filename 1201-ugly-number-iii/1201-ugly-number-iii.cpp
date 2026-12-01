class Solution {
public:
    #define ll long long
    int nthUglyNumber(int n, int a, int b, int c) {
        ll low = 0, high = 1e10;
        ll res = 0;
        auto lcm = [&](ll s, ll t){
            return s/__gcd(s,t)*t;
        };
        auto check = [&](ll mid){
            ll x = mid/a;
            ll y = mid/b;
            ll z = mid/c;
            ll xy = mid/lcm(a,b);
            ll yz = mid/lcm(b,c);
            ll zx = mid/lcm(c,a);
            ll xyz = mid/(lcm(a, lcm(b,c)));
            ll ans = x + y + z - xy - yz - zx + xyz;
            return ans >= n;
        };
        while(low <= high) { 
            ll mid = low + (high - low ) / 2;
            if(check(mid)){
                res = mid;
                high = mid - 1;
            }
            else low = mid + 1;
        }
        return res;
    }
};