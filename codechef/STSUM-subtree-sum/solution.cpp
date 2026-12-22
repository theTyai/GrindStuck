#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main(){
  int n;
  cin>>n;
  vector<vector<int>> g(n+1);
  for(int i=0; i<n-1; i++){
    int u,v;
    cin>>u>>v;
    g[u].push_back(v);
    g[v].push_back(u);
  }
  vector<int> p(n+1,0), o;
  o.reserve(n);
  queue<int> q;
  q.push(1);
  while(!q.empty()){
    int u=q.front();
    q.pop();
    o.push_back(u);
    for(int v:g[u]) if(v!=p[u]) p[v]=u, q.push(v);
  }
  vector<long long> s(n+1);
  for(int i=1; i<=n; i++) s[i]=i;
  for(int i=n-1; i>=1; i--){
    int u=o[i];
    s[p[u]]+=s[u];
  }
  for(int i=1; i<=n; i++) cout<<s[i]<<" ";
  return 0;
}
