class Solution {
public:
    int minimumBuckets(string ham) {
        int c=0, n=ham.length();
        for(int i=0; i<n; i++){
            if(ham[i]!='H') continue;
            if(i>0 && ham[i-1]=='B') continue;
            if(i+1<n && ham[i+1]=='.') ham[i+1]='B', c++;
            else if(i>0 && ham[i-1]=='.') ham[i-1]='B', c++;
            else return -1;
        }
        return c;
    }
};