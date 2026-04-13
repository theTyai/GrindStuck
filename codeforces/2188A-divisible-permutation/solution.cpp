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
    vector<int> p(n);
    int l=1,r=n;
    for(int i=n-1;i>=0;i--) if((n-1-i)%2==0) p[i]=l++; else p[i]=r--;
    for(int i=0;i<n;i++) cout<<p[i]<<(i==n-1?"":" ");
    cout<<"\n";
  }
  return 0;
}
