class Solution {
public:
    vector<int> topo(vector<vector<int>>& g, vector<int>& deg, int id){
        queue<int> q;
        for(int i = 0; i < id; i++){
            if(deg[i] == 0) q.push(i);
        }
        vector<int> res;
        while(!q.empty()){
            int curr = q.front();
            q.pop();
            res.push_back(curr);
            for(auto &ele : g[curr]){
                deg[ele]--;
                if(deg[ele] == 0) q.push(ele);
            }
        }
        if(res.size() == id) return res;
        return {};
    }

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int id = m;
        for(int i = 0; i < n; i++){
            if(group[i] == -1){
                group[i] = id;
                id++;
            }
        }

        vector<vector<int>> g(n);
        vector<int> deg(n, 0);

        vector<vector<int>> g1(id);
        vector<int> deg2(id, 0);
        set<pair<int, int>> vis;

        for(int i = 0; i < n; i++){
            for(auto &ele : beforeItems[i]){
                g[ele].push_back(i);
                deg[i]++;

                if(group[ele] != group[i]){
                    if(vis.find({group[ele], group[i]}) == vis.end()){
                        vis.insert({group[ele], group[i]});
                        g1[group[ele]].push_back(group[i]);
                        deg2[group[i]]++;
                    }
                }
            }
        }

        vector<int> arr = topo(g1, deg2, id);
        if(arr.empty()) return {};

        vector<int> arr1 = topo(g, deg, n);
        if(arr1.empty()) return {};

        vector<vector<int>> mp(id);
        for(auto &ele : arr1){
            mp[group[ele]].push_back(ele);
        }

        vector<int> ans;
        for(auto &ele : arr){
            for(auto &ele1 : mp[ele]){
                ans.push_back(ele1);
            }
        }
        return ans;
    }
};