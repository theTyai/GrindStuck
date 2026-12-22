#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n,m;
    cin>>n>>m;
    string a,b;
    cin>>a>>b;
    int i=0;
    while(i<n && i<m){
      if(a[i]==b[i]) i++;
      else break;
    }
    cout<<a.substr(0, i)<<endl;
  }
}
