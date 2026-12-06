class Solution {
public:
    vector<int> topo;
    map<int, vector<int>> g;
    void dfs(int node){
        while(!g[node].empty()){
            int next = g[node].back();
            g[node].pop_back();
            dfs(next);
        }
        topo.push_back(node);
    }
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        int n = pairs.size();
        map<int,int> in, out;
        for(int i = 0; i < n; i++){
            int a = pairs[i][0];
            int b = pairs[i][1];
            g[a].push_back(b);
            in[b]++;
            out[a]++;
        }
        int start = pairs[0][0];
        for(auto &[node, val] : out){
            if(val - in[node] == 1){
                start = node;
                break;
            }
        }
        dfs(start);
        reverse(topo.begin(), topo.end());
        vector<vector<int>> res;
        for(int i = 1; i < topo.size(); i++){
            res.push_back({topo[i-1], topo[i]});
        }
        return res;
    }
};