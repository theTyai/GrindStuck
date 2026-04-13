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
    vector<pair<int, bool>> v(n);
    for(int i=0; i<n; i++){
      cin>>v[i].first;
      if(i%2==0) v[i].second = true;
      else v[i].second = false;
    }
    sort(v.begin(), v.end());
    bool ans = true;
    for(int i=0; i<n-1; i++){
      if(v[i].second == v[i+1].second){
        ans = false;
        break;
      }
    }
    if(ans) cout<<"YES"<<endl;
    else cout<<"NO"<<endl;
  }
}
