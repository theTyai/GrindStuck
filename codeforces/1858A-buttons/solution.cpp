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
    int a,b,c;
    cin>>a>>b>>c;
    if(c%2==1)
    {
      if(b>a) cout<<"Second"<<endl;
      else cout<<"First"<<endl;
    }
    else
    {
      if(a>b) cout<<"First"<<endl;
      else cout<<"Second"<<endl;
    }
  }
  return 0;
}
