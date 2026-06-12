#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  string s;
  cin>>s;
  set<char> st(s.begin(), s.end());
  if(st.size()%2==0) cout<<"CHAT WITH HER!";
  else cout<<"IGNORE HIM!";
}
