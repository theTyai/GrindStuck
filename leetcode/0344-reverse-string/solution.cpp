class Solution {
public:
    void rev(vector<char>& s, int l, int r){
        if(l>=r) return;
        swap(s[l], s[r]);
        return rev(s, l+1, r-1);
    }
    void reverseString(vector<char>& s) {
        rev(s, 0, s.size()-1);
    }
};
