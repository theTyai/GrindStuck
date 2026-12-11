#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}
void fast_io() {ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);}

int main() {
  fast_io();
  int t;
  cin>>t;
  while(t--) {
    int n, ans=-1;
    cin>>n;
    vector<int> a(n);
    for(int &x:a) cin>>x;
    sort(a.begin(), a.end());
    for(int x:a) {
      if(x%3!=2) {
        ans=x;
        break;
      }
    }
    cout<<ans<<endl;
  }
  return 0;
}
