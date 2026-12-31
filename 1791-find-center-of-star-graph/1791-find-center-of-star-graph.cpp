class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        unordered_set<int> s;
        for(int i = 0; i < edges.size(); i++){
            if(s.count(edges[i][0])) return edges[i][0];
            if(s.count(edges[i][1])) return edges[i][1];
            s.insert(edges[i][0]);
            s.insert(edges[i][1]);
        }
        return 0;
    }
};