#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--){
    int n;
    cin>>n;
    string s;
    cin>>s;
    char mx='a';
    for(char c:s) if(c>mx) mx=c;
    cout<<mx-'a'+1<<endl;
  }
}
