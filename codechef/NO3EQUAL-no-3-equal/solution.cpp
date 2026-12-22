#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main(){
  int t;
  cin>>t;
  while(t--){
    int n;
    cin>>n;
    string s;
    cin>>s;
    int c=0, i=0;
    while(i+2<n){
      if(s[i]==s[i+1] && s[i+1]==s[i+2]) c++, i+=3;
      else i++;
    }
    cout<<c<<endl;
  }
}
