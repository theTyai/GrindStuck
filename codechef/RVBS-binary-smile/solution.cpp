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
    string a,b;
    cin>>a>>b;
    if(a==b) cout<<0<<endl;
    else
    {
      int oa=0, ob=0;
      vector<int> pA, pB;
      for(int i=0; i<n; i++) if(a[i]=='1') oa++, pA.push_back(i);
      for(int i=0; i<n; i++) if(b[i]=='1') ob++, pB.push_back(i);
      if(oa!=ob) cout<<-1<<endl;
      else 
      {
        int ans=0;
        for(int i=0; i<oa; i++) if(pA[i]!=pB[i]) ans++;
        cout<<ans<<endl;
      }
    }
  }
}
