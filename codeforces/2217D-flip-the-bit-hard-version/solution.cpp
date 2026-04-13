#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0)return a;return gcd(b,a%b);}

int main()
{
  int t;
  cin>>t;
  while(t--)
  {
    int n,k;
    cin>>n>>k;
    vector<int> d(n+2),p(k);
    for(int i=1;i<=n;i++)cin>>d[i];
    for(int i=0;i<k;i++)cin>>p[i];
    d[0]=d[p[0]];
    d[n+1]=d[p[0]];
    int m=0,s=0,c=0,j=0;
    for(int i=0;i<=n;i++){
      if(d[i]!=d[i+1])c++;
      if(j<k&&i+1==p[j]){
        m=max(m,c);
        s+=c;
        c=0;
        j++;
      }
    }
    m=max(m,c);
    s+=c;
    cout<<max(s/2,m)<<endl;
  }
}
