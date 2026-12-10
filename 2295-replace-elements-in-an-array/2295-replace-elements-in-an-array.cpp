class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int  n = nums.size();
        map<int,vector<int>> mp;
        for(int i = 0; i < n; i++){
            mp[nums[i]].push_back(i);
        }

        int m = operations.size();
        for(int i = 0; i < m; i++){
            int a = operations[i][0];
            int b = operations[i][1];

            if(mp.find(a) != mp.end()){
                auto it = mp.find(a);
                mp[b] = it->second;
                mp.erase(it);
            }
        }
        for(auto &ele : mp){
            int val = ele.first;
            auto &v = ele.second;
            for(auto &it : v){
                nums[it] = val;
            }
        }
        return nums;
    }
};