
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> cnt(n+1, 0), d(n+1, 0);

        for(auto &x : items) cnt[x[0]]++;

        for(int i = 1; i <= n; i++){
            d[i] = -1;
            for(int j = i; j <= n; j += i){
                d[i] += cnt[j];
            }
        }

        vector<pair<int,int>> v;
        int mini = 1e9;
        for(auto &x : items) mini = min(mini, x[1]);
        
        for(auto &x : items){
            v.push_back({x[1], d[x[0]]});
        }

        sort(v.begin(), v.end());
        long long ans = 0;

        for(auto &[p, d] : v){
            if(p > 2LL*mini) break;
            long long take = min(1LL*d, 1LL*budget/p);
            ans += 2*take;
            budget -= take*p;
        }
        ans += budget/mini;
        return ans;
    }
};
