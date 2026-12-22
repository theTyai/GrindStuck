#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b) {if(b==0) {return a;} return gcd(b,a%b);}

int main(){
  int t;
  cin>>t;
  while(t--){
    int n;
    cin>>n;
    vector<pair<int,int>> d(n);
    for(int i=0; i<n; i++){
      cin>>d[i].first;
      d[i].second=i+1;
    }
    sort(d.begin(), d.end());
    for(auto x:d)cout<<x.second<<" ";
    cout<<endl;
  }
}
