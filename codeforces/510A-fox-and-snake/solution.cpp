#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int n,m;
  cin>>n>>m;
  for(int i=0; i<n; i++) {
    if(i%2==0) cout<<string(m,'#')<<endl;
    else{
      if((i/2)%2==0) cout<<string(m-1,'.')<< "#"<<endl;
      else cout<<"#"<<string(m-1,'.')<<endl;
    }
  }
}

