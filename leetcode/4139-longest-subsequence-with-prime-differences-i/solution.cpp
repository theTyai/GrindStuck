class Solution {
public:
    int longestGoodSubsequence(vector<int>&a){
        int n=a.size();
        set<int>st;
        for(int i=2;i<n;i++){
            bool f=1;
            for(int j=2;j*j<=i;j++){
                if(i%j==0){
                    f=0;
                    break;
                }
            }
            if(f)st.insert(i);
        }
        vector<int>tmp(n,1);
        int ans=1;
        for(int i=0;i<n;i++){
            for(int j=0;j<i;j++){
                int d=i-j;
                if(st.find(d)!=st.end()) tmp[i]=max(tmp[i],tmp[j]+1);
            }
            ans=max(ans,tmp[i]);
        }
        return ans;
    }
};
