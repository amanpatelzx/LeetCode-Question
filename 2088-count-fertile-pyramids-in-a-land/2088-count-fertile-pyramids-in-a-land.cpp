class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();

        vector<vector<int>> arr = grid;
        int res = 0;
        for(int i = n-2; i >= 0; i--){
            for(int j = 1; j < m-1; j++){
                if(arr[i][j] == 0) continue;
                int leftD = arr[i+1][j-1];
                int rightD = arr[i+1][j+1];
                int down = arr[i+1][j];

                if(down != 0){
                    res += min(leftD, rightD);
                    arr[i][j] = min(leftD, rightD) + 1;
                }
            }
        }

        for(int i = 1; i < n; i++){
            for(int j = 1; j < m-1; j++){
                if(grid[i][j] == 0) continue;
                int leftD = grid[i-1][j-1];
                int rightD = grid[i-1][j+1];
                int down = grid[i-1][j];

                if(down != 0){
                    res += min(leftD, rightD);
                    grid[i][j] = min(leftD, rightD) + 1;
                }
            }
        }

        // int res = 0;
        // for(int i = 0; i < n; i++){
        //     for(int j = 0; j < m; j++){
        //         if(arr[i][j] != 0) res += arr[i][j] - 1;
        //     }
        // }
        // for(int i = 0; i < n; i++){
        //     for(int j = 0; j < m; j++){
        //         if(grid[i][j] != 0) res += grid[i][j] - 1;
        //     }
        // }

        return res;
        
    }
};