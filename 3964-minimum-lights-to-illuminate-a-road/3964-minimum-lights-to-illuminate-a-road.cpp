class Solution {
public:
    int minLights(vector<int>& v) {
        int n = v.size();
        vector<vector<int>> range;
        for(int i = 0; i < n; i++){
            if(v[i] != 0){
                int left = max(0,i-v[i]);
                int right = min(n-1, i+v[i]);
                range.push_back({left,right});
            }
        }
        sort(range.begin(), range.end());

        vector<vector<int>> newRange;
        if(range.size() != 0){
            int m = range.size();
            int prev = range[0][0];
            int justPrev = range[0][1];
            for(int i = 1; i < m; i++){
                int l = range[i][0];
                int r = range[i][1];

                if(l <= justPrev){
                    justPrev = max(r, justPrev);
                }
                else{
                    newRange.push_back({prev, justPrev});
                    prev = l;
                    justPrev = r;
                }
            }
            newRange.push_back({prev, justPrev});
        }
        else{
            return (n+2)/3;
        }
        int res = 0;
        int leftCnt = -1;
        int k = newRange.size();
        for(int i = k-1; i >= 0; i--){
            if(i == k-1){
                int l = newRange[i][1];
                if(l < n-1){
                    int diff = n-1-l;
                    res += (diff + 2) / 3;
                }
            }else{
                int l = newRange[i][1];
                int r = newRange[i+1][0];
                int diff = r - l - 1;
                res += (diff + 2) / 3;
            }
        }
        int l = newRange[0][0];
        if(l > 0){
            int diff = l;
            res += (diff + 2) / 3;
        }
        return res;
    }
};