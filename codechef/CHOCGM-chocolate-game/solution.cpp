#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0){return a;}return gcd(b,a%b);}

int main(){
  int t;
  cin>>t;
  while(t--){
    int n;
    cin>>n;
    ll sum=0,odd=0;
    for(int i=0;i<n;i++){
      ll x;
      cin>>x;
      sum+=x;
      if(x%2!=0) odd++;
    }
    if(sum%2==0) cout<<sum-odd/2<<endl;
    else cout<<(odd-1)/2<<endl;
  }
  return 0;
}
