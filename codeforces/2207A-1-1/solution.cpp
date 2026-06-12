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
    int a=0,b=0;
    string d;
    cin>>d;
    for(int i=1; i<n-1; i++)
    {
      if(d[i-1]=='1'&&d[i+1]=='1') d[i]='1';
    }
    for(char x:d) if(x=='1') a++;
    for(int i=1; i<n-1; i++)
    {
      if(d[i-1]=='1'&&d[i+1]=='1') d[i]='0';
    }
    for(char x:d) if(x=='1') b++;
    cout<<b<<" "<<a<<endl;
  }
}
