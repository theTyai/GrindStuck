#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0){return a;}return gcd(b,a%b);}

int main(){
  int t;
  cin>>t;
  while(t--){
    int n;
    cin>>n;
    string s;
    cin>>s;
    bool c=true;
    for(int i=0;i<n/2;i++){
      if(s[i]=='?'&&s[n-i-1]=='?'){c=false;break;}
    }
    if(n%2==1&&s[n/2]=='?') c=false;
    cout<<(c?"YES":"NO")<<endl;
  }
}
