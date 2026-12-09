class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = s.size();
        int m = sub.size();
        map<char, array<int, 130>> mp;
        for(auto &ele : mappings){
            mp[ele[0]][ele[1]] = 1;
        }

        for(int i = 0; i < n-m+1; i++){
            bool ok = 1;
            for(int j = 0; j < m; j++){
                if(sub[j] != s[i+j]){
                    if(mp[sub[j]][s[i+j]] == 0){
                        ok = 0;
                        break;
                    }
                }
            }
            if(ok) return true;
        }
        return false;
    }
};