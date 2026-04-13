#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  // Added fast I/O so you don't TLE on N = 200,000
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  
  int t;
  cin>>t;
  while(t--)
  {
    int n;
    cin>>n;
    vector<int> d(n), b;
    for(int i=0; i<n; i++) 
    {
      cin>>d[i];
      if(d[i]>i+1) b.push_back(d[i]);
    }
    sort(b.begin(), b.end());
    int k=b.size();
    int a=n-k;
    for(int i=0; i<k; i++) a=max(a, b[i]-1-i);
    cout<<a<<endl;
  }
}
