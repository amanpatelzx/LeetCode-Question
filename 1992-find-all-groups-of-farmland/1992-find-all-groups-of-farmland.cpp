class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int n = land.size();
        int m = land[0].size();

        vector<vector<int>> res;

        vector<vector<int>> vis(n, vector<int> (m, 0));

        for(int i = 0; i < n; i++){
            for(int j = 0; j < m; j++){
               if(vis[i][j] || land[i][j] == 0) continue;
                int r1 = i, c1 = j;
                int r2 = i, c2 = j;
                vis[i][j] = 1;
                while(c2+1 < m && land[r1][c2+1] == 1){
                    c2++;
                    vis[r1][c2] = 1;
                }
                while(true){
                    bool down = 0;
                    if(r2+1 >= n) break;
                    for(int jj = j; jj <= c2; jj++){
                        if(land[r2+1][jj] == 0){
                            down = 1;
                            break;
                        }
                    }
                    if(!down){
                        r2++;
                        for(int jj = j; jj <= c2; jj++){
                            vis[r2][jj] = 1;
                        }
                    }
                    else break;
                }
                res.push_back({r1,c1, r2,c2});
            }
        }
        return res;
    }
};