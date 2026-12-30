class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        map<string,int> mp;
        for(auto &ele : arr) mp[ele]++;
        int cnt = 0;
        for(auto &ele : arr){
            if(mp[ele] == 1){
                cnt++;
            }
            if(cnt == k) return ele;
        }
        return "";
    }
};