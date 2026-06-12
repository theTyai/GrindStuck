#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n,c=0;
    cin>>n;
    vector<int> d(n);
    for(int &x:d) {cin>>x; if(x==2) c++;}
    if(c==0) cout<<1<<endl;
    else if(c%2!=0) cout<<-1<<endl;
    else
    {
      int i=0,t=0;
      while(t<(c/2))
      {
        if(d[i]==2) t++;
        i++;
      }
      cout<<i<<endl;
    }
    
  }
}
