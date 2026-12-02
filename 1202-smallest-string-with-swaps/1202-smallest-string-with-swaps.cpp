class Solution {
public:
    vector<int> parent, rank;
    int find(int a){
        if(parent[a] == a) return a;
        return parent[a] = find(parent[a]);
    }
    void UNION(int a, int b){
        int x = find(a);
        int y = find(b);
        if(x == y) return;
        if(rank[x] > rank[y]) parent[y] = x;
        else if(rank[x] < rank[y]) parent[x] = y;
        else {
            parent[y] = x;
            rank[x]++;
        }
    }
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n+1);
        rank.resize(n+1, 0);
        for(int i = 0; i <= n; i++) parent[i] = i;
        for(auto &ele : pairs){
            UNION(ele[0], ele[1]);
        }
        vector<multiset<char>> pq(n+1);
        for(int i = 0; i < n; i++){
            char ch = s[i];
            int idx = find(i);
            pq[idx].insert(ch);
        }
        for(int i = 0; i < n; i++){
            int idx = find(i);
            auto it = pq[idx].begin();
            s[i] = *it;
            pq[idx].erase(it);
        }
        return s;
    }
};