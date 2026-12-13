class Solution {
public:
    void f(string &s, int j){
        char ch = s[j];
        for(int i = 0; i < s[j+1] - '0'; i++){
            ch++;
        }
        s[j+1] = ch;
    }
    string replaceDigits(string s) {
        int n = s.size();
        for(int i = 0; i < n; i += 2){
            f(s, i);
        }
        return s;
    }
};