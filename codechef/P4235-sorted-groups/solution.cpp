#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0)return a;return gcd(b,a%b);}

int main(){
  int t;cin>>t;
  while(t--){
    int n;
    cin>>n;
    string s;
    cin>>s;
    vector<int>a,b,fa(26),fb(26);
    int ma=-1,mb=-1;
    for(int i=0;i<n;i++){
      int x=s[i]-'a',ca=0,cb=0;
      for(int j=0;j<=x;j++) ca+=fa[j];
      for(int j=0;j<=x;j++) cb+=fb[j];
      int pa=(ca==a.size()?i:a[ca]), pb=(cb==b.size()?i:b[cb]);
      if(pa>pb){
        a.push_back(i);
        fa[x]++;
        ma=max(ma,x);
      }else if(pb>pa){
        b.push_back(i);
        fb[x]++;
        mb=max(mb,x);
      }else{
        if(ma>mb){
          a.push_back(i);
          fa[x]++;
          ma=max(ma,x);
        }else{
          b.push_back(i);
          fb[x]++;
          mb=max(mb,x);}
      }
    }
    int p=0;
    for(int i=0;i<26;i++) while(fa[i]--) s[a[p++]]=i+'a';
    p=0;
    for(int i=0;i<26;i++)while(fb[i]--) s[b[p++]]=i+'a';
    cout<<s<<endl;
  }
}
