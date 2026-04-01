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
    vector<ll> a(n);
    for(int i=0; i<n; i++) cin>>a[i];
    vector<ll>minArr=a;
    while(minArr.size()>1) 
    {
      ll x=minArr[0]+2*minArr[1];
      minArr.erase(minArr.begin());
      minArr[0]=x;
    }
    ll minVal=minArr[0];
    vector<ll> maxArr=a;
    while(maxArr.size()>1) 
    {
      int sz=maxArr.size();
      ll x=maxArr[sz-2]+2*maxArr[sz-1];
      maxArr.pop_back();
      maxArr[sz-2]=x;
    }
    ll maxVal=maxArr[0];

    cout<<minVal<<" "<<maxVal<<endl;
  }
}
