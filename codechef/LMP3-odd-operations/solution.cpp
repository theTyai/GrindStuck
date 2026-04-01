#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() 
{
  int t;
  cin>>t;
  while(t--) 
  {
    ll n;
    cin>>n;
    if(n%2!=0) 
    {
      cout<<0<<endl;
      continue;
    }
    bool f=false;
    ll tmp=n;
    while(tmp>0) 
    {
      if((tmp%10)%2!=0) f=true;
      tmp/=10;
    }
    if(f) 
    {
      cout<<1<<endl;
      continue;
    }
    int c=0;
    bool p=false;
    while(n>0) 
    {
      ll mx=0, tm=n;
      while(tm>0) {mx=max(mx, tm%10);tm/=10;}
      n-=mx;
      c++;
      if(n==0) break;
      if(n%2!=0) 
      {
        cout<<c<<endl;
        p=true;
        break;
      }
      bool fd=false;
      ll t2=n;
      while(t2>0) 
      {
        if((t2%10)%2!=0) fd=true;
        t2/=10;
      }
      if(fd) 
      {
        cout<<c+1<<endl;
        p=true;
        break;
      }
    }
    if(!p) cout<<-1<<endl;
  }
}
