class Solution {
public:
    int dp[41][41][2001];
    int n1, n2;
    bool f(string& s1, string& s2, int i, int j, int diff){
        if(i == n1 && j == n2){
            return diff == 0;
        }
        if(dp[i][j][diff + 1000] != -1) return dp[i][j][diff + 1000];
    
        bool ans = false;
        if(i < n1 && (s1[i] >= '0' && s1[i] <= '9')){
            int num = 0;
            for(int k = i; k < n1 && (s1[k] >= '0' && s1[k] <= '9'); k++){
                num = num * 10 + (s1[k] - '0');
                if(f(s1, s2, k + 1, j, diff + num)){
                    ans = true;
                    break;
                }
            }
        }
        else if(j < n2 && (s2[j] >= '0' && s2[j] <= '9')){
            int num = 0;
            for(int k = j; k < n2 && (s2[k] >= '0' && s2[k] <= '9'); k++){
                num = num * 10 + (s2[k] - '0');
                if(f(s1, s2, i, k + 1, diff - num)){
                    ans = true;
                    break;
                }
            }
        }
        else{
            if (diff == 0){
                if(i < n1 && j < n2 && s1[i] == s2[j]){
                    ans = f(s1, s2, i + 1, j + 1, 0);
                }
            }
            else if (diff > 0){
                if(j < n2){
                    ans = f(s1, s2, i, j + 1, diff - 1);
                }
            } 
            else{
                if(i < n1){
                    ans = f(s1, s2, i + 1, j, diff + 1);
                }
            }
        }
        return dp[i][j][diff + 1000] = ans;
    }

    bool possiblyEquals(string s1, string s2) {
        n1 = s1.size();
        n2 = s2.size();
        memset(dp, -1, sizeof(dp));
        return f(s1, s2, 0, 0, 0);
    }
};
