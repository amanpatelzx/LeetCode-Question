class Solution {
public:
    /*
        total way of select is (n*m-k)C(k-2) * (total sum of each pair of manhattan distance);
        total sum of each pair of manhattan distance : sigma(xi - xj) + sigma(yi - yj) over 2d plane
        after solveing  => n^2*m*(m^2-1)/6 + m^2*n*(n^2-1)/6

        final ans =  (n*m-k)C(k-2) * ( n^2*m*(m^2-1)/6 + m^2*n*(n^2-1)/6 )

        nCr = n!/((n-r)!*r!);
    */
    #define ll long long 
    int M = 1e9 + 7;
    ll dpFact[1000003];
    ll f(ll a, ll b){
        if(b == 0) return 1;
        ll tt = f(a, b/2);
        tt = (tt * tt) % M;
        if(b % 2 == 1) tt = (tt * a) % M;
        return tt % M;
    }
    ll fact(ll n){
        if(n <= 1) return 1;
        if(dpFact[n] != -1) return dpFact[n];
        ll res = (1LL*n*fact(n-1)) % M;
        return dpFact[n] = res;
    }
    int distanceSum(int m, int n, int k) {
        ll six = f(6, M - 2);
        ll x = (((( 1LL*((((1LL*n*n) % M) * m) % M) *(((1LL*m*m) % M)-1))) % M) * six) % M;
        ll y = ((((1LL*((((1LL*m*m) % M) *1LL*n) % M) *(((1LL*n*n) % M)-1)) ) % M) * six) % M;
        memset(dpFact, -1, sizeof(dpFact));

        ll a = fact(n*m-2);
        ll b = fact(n*m-2 - (k-2));
        ll c = fact(k-2);
        ll d = (b*c) % M;

        ll D = f(d, M-2);
        ll ans = (a * D) % M;
        ans = (ans * (x + y) % M) % M;
        return ans;
    }
};