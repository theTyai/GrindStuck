class Solution {
public:
    string resultingString(string s) {
        string a="";
        for(char c:s){
            if(a.empty()) a.push_back(c);
            else if(abs(a.back()-c)==1 || abs(a.back()-c)==25){
                a.pop_back();
            }else{
                a.push_back(c);
            }
        }
        return a;
    }
};