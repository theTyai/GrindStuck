#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int l,a,b;
    cin>>l>>a>>b;
    vector<bool> visited(l, false);
    int c=a,ans = a;
    while (!visited[c]) 
    {
      visited[c]=true;
      ans=max(ans, c);
      c=(c+b)%l;
    }
    cout<<ans<<endl;
  }
}
