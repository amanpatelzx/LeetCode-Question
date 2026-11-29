class Solution {
public:

//
    int find(vector<int> &parent, int i){
        if(parent[i] == i) return i;
        return parent[i] = find(parent, parent[i]);
    }
    void Union(vector<int> &parent, vector<int> &rank, int a, int b){
        int x = find(parent, a);
        int y = find(parent, b);

        if(x == y) return;

        if(rank[x] > rank[y]){
            parent[y] = x;
        }
        if(rank[x] <= rank[y]){
            parent[x] = y;
        }
    }
    vector<bool> friendRequests(int n, vector<vector<int>>& restri, vector<vector<int>>& req) {
        vector<int> parent(n+1);
        for(int i = 0; i <= n; i++){
            parent[i] = i;
        }
        vector<int> rank(n+1);
        // vector<vector<int>> V(n+1);
        // for(auto &ele : restri){
        //     int x = ele[0];
        //     int y = ele[1];
        //     V[x].push_back(y);
        //     V[y].push_back(x);
        // }
        int m = req.size();
        vector<bool> res(m, false);
        for(int i = 0; i < m; i++){
            int u = req[i][0];
            int v = req[i][1];

            int x = find(parent, u);
            int y = find(parent, v);
            bool ok = true;
            for(auto &ele : restri){
                int x1 = find(parent, ele[0]);
                int y1 = find(parent, ele[1]);

                if((x == x1 && y == y1) || (x == y1 && y == x1)){
                    ok = false;
                    break;
                }
            }
            if(ok){
                Union(parent, rank, u, v);
                res[i] = true;
            }
            
        }
        return res;
    }
};