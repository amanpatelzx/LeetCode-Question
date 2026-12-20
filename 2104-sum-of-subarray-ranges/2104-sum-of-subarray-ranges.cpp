class Solution {
public:
    #define ll long long
    vector<pair<ll,ll>> seg;
    void buildSeg(vector<int> &v, int node, int l, int r){
        if(l == r){
            seg[node].first = v[l];
            seg[node].second = v[l];
            return;
        }
        int mid = (r - l) / 2 + l;
        buildSeg(v, 2*node + 1, l, mid);
        buildSeg(v, 2*node + 2, mid+1, r);
        seg[node].first = max(seg[2*node+1].first, seg[2*node+2].first);
        seg[node].second = min(seg[2*node+1].second, seg[2*node+2].second);
        return;
    }

    pair<ll,ll> get_min_max(int node, int low, int high, int l, int r){
        if(low >= l && high <= r) return seg[node];
        if(high < l || low > r) return {LLONG_MIN, LLONG_MAX};
        pair<ll,ll> res;
        int mid = (high - low)/ 2 + low;
        auto a = get_min_max(2*node+1, low, mid, l, r);
        auto b = get_min_max(2*node+2, mid+1, high, l, r);
        res.first = max(a.first, b.first);
        res.second = min(a.second, b.second); 
        return res;
    }
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        seg.resize(4*n);
        buildSeg(nums, 0, 0, n-1);
        ll res = 0;
        for(int i = 0; i < n; i++){
            for(int j = i; j < n; j++){
                auto a = get_min_max(0, 0, n - 1, i, j);
                res += abs(a.first - a.second);
            }
        }
        return res;
    }
};