#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main(){
  int t;
  cin>>t;
  while(t--)
  {
    int n;
    cin>>n;
    vector<int>d(n);
    for(auto &x:d) cin>>x;
    int e=n, ans=0;
    for(int i=n-1; i>=0; i--){
      if(d[i]==e) e--;
      else{ans=d[i]; break;}
    }
    cout<<ans<<endl;
  }
}
