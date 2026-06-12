#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n,k;
    cin>>n>>k;
    string s;
    cin>>s;
    vector<int> c(k, 0);
    for (int i=0; i<n; ++i) if(s[i]=='1') c[i % k]++;

    bool p=true;
    for(int i=0; i<k; ++i){
        if(c[i]%2!=0){
            p=false;
            break;
        }
    }
    cout<<(p?"YES":"NO")<<endl;
  }
}
