#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b){ if(b==0) return a; return gcd(b,a%b); }

int main(){
  int t; 
  cin>>t;
  while(t--){
    int n,c; 
    cin>>n>>c;
    vector<int>a(n),b(n),x,y;
    for(int &i:a) cin>>i;
    for(int &i:b) cin>>i;

    ll a1=INT_MAX,a2=INT_MAX,s=0;
    bool ok=1;

    for(int i=0;i<n;i++){
      if(a[i]<b[i]) ok=0;
      else s+=a[i]-b[i];
    }
    if(ok) a1=s;

    x=a; 
    y=b;
    sort(x.begin(),x.end());
    sort(y.begin(),y.end());

    s=0; ok=1;
    for(int i=0;i<n;i++){
      if(x[i]<y[i]){
        ok=0;
        break;
      }
      s+=x[i]-y[i];
    }
    if(ok) a2=s+c;

    ll ans=min(a1,a2);
    cout<<(ans==INT_MAX?-1:ans)<<endl;
  }
}
