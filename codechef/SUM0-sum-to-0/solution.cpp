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
    vector<int> a(n);
    if(n==1) cout<<-1<<endl;
    else if(n%2==0)
    {
      for(int i=0; i<n; i++)
      {
        if(i%2==0) cout<<-1<<" ";
        else cout<<1<<" ";
      }
      cout<<endl;
    }
    else
    {
      for(int i=0; i<n-3; i++)
      {
        if(i%2==0) cout<<-1<<" ";
        else cout<<1<<" ";
      }
      cout<<"1 2 -3"<<endl;
    }
  }
}
