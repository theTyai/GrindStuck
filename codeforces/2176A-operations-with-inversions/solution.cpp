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
    vector<int> d(n);
    for (int &x:d) cin>>x;
    int removed=0;
    for (int i=0; i<d.size()-1; i++) {
      int j=i+1;
      while(j<d.size()) if(d[i]>d[j]){d.erase(d.begin() + j); removed++;} else j++;
    }

    cout<<removed<<endl;
  }
}
