#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  vector<vector<int>> d(5, vector<int>(5));
  int x=0,y=0;
  for(int i=0; i<5; i++) for(int j=0; j<5; j++) {cin>>d[i][j]; if(d[i][j]==1) x=i,y=j;}
  cout<<abs(2-x)+abs(2-y)<<endl;
}
