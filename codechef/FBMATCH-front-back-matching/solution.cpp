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
    string s;
    cin>>s;
    unordered_set<char> st;
    for(char c:s) st.insert(c);
    cout<<(s.length()==st.size()?"NO":"YES")<<endl;
  }
}
