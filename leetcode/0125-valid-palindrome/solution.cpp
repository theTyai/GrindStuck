class Solution {
public:
    bool isPalindrome(string s) {
        string d="";
        for(char c:s) if(isalnum(c)) d+=tolower(c);
        int l=0, r=d.length()-1;
        while(l<=r){
            if(d[l]!=d[r]) return false;
            l++, r--;
        }
        return true;
    }
};
