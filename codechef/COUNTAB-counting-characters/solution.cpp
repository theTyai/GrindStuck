#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    unordered_map<char, int> mp;
    int n;
    cin>>n;
    string s;
    cin>>s;
    for(char c:s) mp[c]++;
    cout<<mp['a']<<" "<<mp['b']<<endl;
  }
}
