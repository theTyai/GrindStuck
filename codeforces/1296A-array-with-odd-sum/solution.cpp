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
    int s=0,o=0,e=0;
    for(int &x:d) {cin>>x, s+=x; if(x%2==0) e++; else o++;}
    if(s%2!=0) cout<<"YES"<<endl;
    else if(o>0 && e>0) cout<<"YES"<<endl;
    else cout<<"NO"<<endl;
  }
}
