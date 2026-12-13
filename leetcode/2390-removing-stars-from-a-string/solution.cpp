class Solution {
public:
    string removeStars(string s) {
        stack<char> d;
        for(char c:s){
            if(c=='*') d.pop();
            else d.push(c);
        }
        string a="";
        while(!d.empty()){
            a+=d.top();
            d.pop();
        }
        reverse(a.begin(), a.end());
        return a;
    }
};
