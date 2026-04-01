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
    int v=100;
    while(n--) 
    {
      int a,b;
      cin>>a>>b;
      if(v<a) v=a;
      else if(v>b) v=b;
    }
    cout<<v<<endl;
  }
  return 0;
}
