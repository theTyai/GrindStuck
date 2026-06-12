#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b){if(b==0){return a;} return gcd(b, a%b);}

int main() {
  int t; 
  cin>>t;
  while(t--) {
    string s; 
    cin>>s;
    int d4=0,c2=0,l13=0,r13=0;
    for(char c:s) {
      if(c=='4') d4++;
      else if(c=='2') c2++;
      else r13++;
    }
    int mx=r13,k=0;
    for(char c:s) {
      if(c=='2') k++;
      else if(c!='4') l13++,r13--;
      mx=max(mx, k+r13);
    }
    cout<<d4+s.length()-d4-mx<<endl;
  }
}
