#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0){return a;}return gcd(b,a%b);}
int main()
{
  int t;
  cin>>t;
  while(t--)
  {
    int n,k;
    cin>>n>>k;
    vector<int> d(n);
    unordered_map<int,int> m;
    for(auto&x:d){
      cin>>x;
      m[x]++;
    }
    vector<int> f;
    int p=d[0];
    for(auto c:m) if(c.first!=p)f.push_back(c.second);
    sort(f.begin(),f.end());
    int r=m.size();
    for(int x:f) if(k>=x){k-=x;r--;} else break;
    cout<<r<<endl;
  }
}
