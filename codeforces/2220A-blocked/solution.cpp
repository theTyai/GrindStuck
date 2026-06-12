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
    vector<int> d(n);
    for(int &x:d) cin>>x;
    sort(d.rbegin(), d.rend());
    bool c=true;
    for(int i=0; i<d.size()-1; i++) if(d[i]==d[i+1]) c=false;
    if(!c) cout<<-1<<endl;
    else 
    {
      for(int x:d) cout<<x<<" ";
      cout<<endl;
    }
  }
}
