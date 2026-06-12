#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--) {
    int n,x,c0=0,c1=0,c2=0,ans=0;
    cin>>n;
    while(n--) {
      cin>>x;
      if(x==0) c0++;
      else if(x==1) c1++;
      else if(x==2) c2++;
    }
    ans+=c0;
    int p=min(c1,c2);
    ans+=p;
    c1-=p;
    c2-=p;
    ans+=c1/3+c2/3;
    cout<<ans<<endl;
  }
}
