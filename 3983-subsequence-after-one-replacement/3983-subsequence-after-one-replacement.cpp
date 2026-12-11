class Solution {
public:
    #define F first
    #define S second
    bool canMakeSubsequence(string s, string t) {
        int n = t.size();
        int m = s.size();
        if(m == 1) return true;
        vector<pair<int,int>> left, right; 
        int j = 0;
        for(int i = 0; i < m; i++){
            while(j < n && s[i] != t[j]) j++;
            left.push_back({i, j});
            j++;
            if(j >= n) break;
        }
        j = n-1;
        for(int i = m-1; i >= 0; i--){
            while(j >= 0 && s[i] != t[j]) j--;
            right.push_back({i, j});
            j--;
            if(j < 0) break;
        }

        reverse(right.begin(), right.end());

        // cout<<"\n";
        // for(auto &ele : left){
        //     cout<<ele.F<<" "<<ele.S<<" ,";
        // }
        // cout<<"\n";
        // for(auto &ele : right){
        //     cout<<ele.F<<" "<<ele.S<<" ,";
        // }
        // cout<<"\n";

        vector<int> l, r;
        for(auto &ele : left) l.push_back(ele.F);
        for(auto &ele : right) r.push_back(ele.F);

        int idx1 = upper_bound(r.begin(), r.end(), 0) - r.begin();
        if(idx1 != r.size() && r[idx1] == 1){
            //cout<<"YES ,";
            if(1 <= right[idx1].S){
                return true;
            }
        }

        for(int i = 0; i < left.size(); i++){
            int I = left[i].F;
            if(i == m-2){
                if(left[i].S < n-1) return true;
            }
            //cout<<I<<" , ";
            int idx = upper_bound(r.begin(), r.end(), I+1) - r.begin();
            //cout<<r[idx]<<" \n";
            if(idx != r.size() && r[idx] == I + 2){
                //cout<<"YES ,";
                if(left[i].S + 2 <= right[idx].S){
                    return true;
                }
            }


        }
       

        return false;

    }
};