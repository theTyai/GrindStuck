#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}


int main(){
  int t;
  cin>>t;
  while(t--){
    ll n;
    cin>>n;
    if(n<10){
      cout<<n<<" 0"<<endl;
      continue;
    }
    if(n==10){
      cout<<-1<<""<<endl;
      continue;
    }
    ll r=n%12,a;
    if(r<=9) a=r;
    else if(r==10) a=22;
    else a=11;
    if(a>n) cout<<-1<<endl;
    else cout<<a<<" "<<n-a<<endl;
  }
}
