#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n;
    cin>>n;
    vector<int> d1(n);
    map<int, int> pos;
    int ans=INT_MAX;
    for(int j=0; j<n; j++)
    {
      cin>>d1[j];
      if(pos.find(d1[j])!=pos.end())
      {
        int i=pos[d1[j]], c=i+(n-1)-j;
        if(c<ans) ans=c;
      }
      else pos[d1[j]]=j;
    }
    if(ans==INT_MAX) cout<<-1<<endl;
    else cout<<ans<<endl;
  }
}
