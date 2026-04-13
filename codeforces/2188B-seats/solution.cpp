#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main()
{
  int t;
  cin>>t;
  while(t--)
  {
    int n;
    cin>>n;
    string s;
    cin>>s;
    vector<int> d;
    for(int i=0;i<n;i++) if(s[i]=='1') d.push_back(i);
    if(d.empty())
    {
      cout<<(n+2)/3<<"\n";
      continue;
    }
    int a=0,l=d[0],r=n-1-d.back();
    a+=l/3+((l%3)/2)+r/3+((r%3)/2);
    for(int i=0;i<d.size()-1;i++) a+=(d[i+1]-d[i]-1)/3;
    cout<<a+d.size()<<"\n";
  }
  return 0;
}
