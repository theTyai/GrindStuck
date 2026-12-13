class Solution {
public:
    int longestGoodSubsequence(vector<int>&a){
        int n=a.size(), mx=*max_element(a.begin(),a.end()), mn=*min_element(a.begin(),a.end()), d=mx-mn;
        vector<bool> p(d+1,1);
        p[0]=0;
        if(d>=1) p[1]=0;
        for(int i=2; i*i<=d; i++) if(p[i]) for(int j=i*i; j<=d; j+=i) p[j]=0;
        vector<int> tp(n,1);
        int ans=1;
        for(int i=0; i<n; i++){
            for(int j=0; j<i; j++){
                int x=abs(a[i]-a[j]);
                if(p[x]) tp[i]=max(tp[i],tp[j]+1);
            }
            ans=max(ans,tp[i]);
        }
        return ans;
    }
};
