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
    ll s=0;
    int o=0,e=0;
    for(int i=0;i<n;i++) {
      int x; 
      cin>>x;
      s+=x;
      if(x%2!=0) o++;
      else e++;
    }
    if(s%2==0) {
      if(e>0) cout<<"Yes"<<endl;
      else cout<<"No"<<endl;
    }else{
      if(o>0) cout<<"Yes"<<endl;
      else cout<<"No"<<endl;
    }
  }
}
