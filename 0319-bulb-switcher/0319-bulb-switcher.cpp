class Solution {
public:
    #define ll long long 
    int f(int n){
        int cnt = 0;
        for(int i = 1; i*i <= n; i++){
            if(n % i == 0){
                cnt++;
                if(i*i != n){
                    cnt++;
                }
            }
        }
        return cnt % 2;
    }
    int bulbSwitch(int n) {
        // for(int i = 1; i < 1000; i++){
        //     cout<<f(i)<<" ";
        // }
        ll curr = 1;
        int res = 0;
        ll inc = 2; 
        while(curr <= n){
            res++;
            curr += inc+1;
            inc += 2;
        }
        return res;
    }
};