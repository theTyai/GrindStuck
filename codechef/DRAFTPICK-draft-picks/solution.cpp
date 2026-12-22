#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){return b?gcd(b,a%b):a;}

int main(){
  int t;
  cin>>t;
  while(t--){
    int n,k;
    cin>>n>>k;
    vector<int> d(n,0);
    int p=0;
    bool r=false;
    for(int i=k;i>=1;i--){
      d[p]+=i;
      if(n==1) continue;
      if(!r) p==n-1?r=true:p++;
      else p==0?r=false:p--;
    }
    cout<<*max_element(d.begin(),d.end())<<endl;
  }
}
