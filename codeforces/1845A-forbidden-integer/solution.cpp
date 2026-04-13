#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n,k,x;
    cin>>n>>k>>x;
    if(x!=1)
    {
      cout<<"Yes"<<endl;
      cout<<n<<endl;
      for(int i=0; i<n; i++) cout<<1<<' ';
      cout<<endl;
    }
    else 
    {
      if(k==1||(k==2&&n%2==1)) cout<<"No"<<endl;
      else
      {
        cout<<"Yes"<<endl;
        if(n%2==0)
        {
          cout<<n/2<<endl;
          for(int i=0; i<(n/2);i++) cout<<2<<' ';
          cout<<endl;
        }
        else
        {
          cout<<(n-3)/2 +1<<endl;
          for(int i=0; i<(n-3)/2; i++) cout<<2<<' ';
          cout<<3<<endl;
        }
      }
    }
  }
}
