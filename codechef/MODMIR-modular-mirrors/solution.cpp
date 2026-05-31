#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0)return a;return gcd(b,a%b);}

int main(){
  int t;
  cin>>t;
  while(t--){
    ll n, m;
    cin>>n>>m;
    if((n+1)%3!=0) cout<<-1<<endl;
    else{
      for(int i=1; i<=n; i++){
        int r=i%6;
        if(r==1||r==2)cout<<1;
        else if(r==4||r==5)cout<<m-1;
        else cout<<0;
        cout<<(i==n?"":" ");
      }
      cout<<endl;
    }
  }
  return 0;
}
