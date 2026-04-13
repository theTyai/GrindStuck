#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}
 
int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n;
    cin>>n;
    vector<string> v(n);
    for(string &s:v) cin>>s;
 
    string res="";
 
    for(string s:v) 
    {
      if(res.empty()) res=s;
      else 
      {
        string f=s+res;
        string b=res+s;
        if(f<b) res=f;
        else res=b;
      }
    }
    cout<<res<<endl;
  }
}
