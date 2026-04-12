class Solution {
public:
  int longestBalanced(string s) {
    int n=s.size(),z=0,o=0;
    for(char c:s)if(c=='0')z++;else o++;
    int m=2*min(z,o),c=n,a=0;
    vector<vector<int>> p(2*n+1);
    p[c].push_back(0);
    for(int j=1;j<=n;++j){
      c+=(s[j-1]=='1'?1:-1);
      p[c].push_back(j);
    }
    vector<int> t(2*n+1,0);
    c=n;
    for(int j=1;j<=n;++j){
      c+=(s[j-1]=='1'?1:-1);
      int x[]={c-2,c,c+2};
      for(int k=0;k<3;++k){
        int v=x[k];
        if(v>=0&&v<=2*n){
          while(t[v]<p[v].size()&&p[v][t[v]]<j-m)t[v]++;
          if(t[v]<p[v].size()&&p[v][t[v]]<=j)a=max(a,j-p[v][t[v]]);
        }
      }
    }
    return a;
  }
};
