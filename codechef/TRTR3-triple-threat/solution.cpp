#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0)return a;return gcd(b,a%b);}

int main(){
  int t;
  cin>>t;
  while(t--){
    int n,x;
    cin>>n>>x;

    vector<int>d(3*n,0);

    int k=max(0,(x-n+1)/2);
    int rem=x;

    for(int i=n-k;i<n;i++){
      d[i]=1;
      d[i+n]=1;
      rem-=2;
    }

    for(int i=0;i<n-k&&rem;i++){
      d[i]=1;
      rem--;
    }

    for(int i=n-k;i<n&&rem;i++){
      d[i+2*n]=1;
      rem--;
    }

    for(int i:d)cout<<i;
    cout<<"\n";
  }
}
