#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}
ll MOD=998244353;

int main(){
  int t;
  cin>>t;
  while(t--)
  {
    int n;
    cin>>n;
    vector<int> d(n);
    for(int &x:d) cin>>x;
    stack<int> st;
    ll ans=1;
    for(int i=n-1; i>=0; i--){
      while(!st.empty() && st.top()<=d[i]) st.pop();
      ans=(ans*(st.size()+1))%MOD;
      st.push(d[i]);
    }
    cout<<ans<<endl;
  }
}
