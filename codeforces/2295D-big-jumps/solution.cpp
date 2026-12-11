#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}
void fast_io() {ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);}

int main(){
  fast_io();
  int t;
  cin>>t;
  while(t--){
    int n;
    string d;
    cin>>n>>d;
    ll ans=0, c=1;
    for(int i=1; i<n; i++){
      bool p=(d[i-1]=='L' || d[i-1]=='R'), q=(d[i]=='L' || d[i]=='R');
      if(p!=q) c=1;
      else{
        if(d[i]!=d[i-1]) ans+=c;
        c++;
      }
    }
    cout<<ans<<endl;
  }
  return 0;
}
