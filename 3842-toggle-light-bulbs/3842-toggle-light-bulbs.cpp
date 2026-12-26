class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        set<int> s;
        int n = bulbs.size();
        for(auto &ele : bulbs){
            if(s.count(ele)){
                s.erase(ele);
            }
            else{
                s.insert(ele);
            }
        }
        vector<int> res;
        for(auto &ele : s) res.push_back(ele);
        return res;
    }
};