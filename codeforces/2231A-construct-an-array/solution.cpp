#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0)return a;return gcd(b,a%b);}

int main(){
  int t;
  cin>>t;
  while(t--){
    int n;
    cin>>n;
    int v=n;
    while(v<n*2) cout<<++v<<" ";
    cout<<endl;
  }
}
