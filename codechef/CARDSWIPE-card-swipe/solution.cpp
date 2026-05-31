#include <bits/stdc++.h>
using namespace std;

int main() {
  int t;
  cin>>t;

  while(t--) {
    int n;
    cin>>n;

    int m=0;
    set<int> s;
    while(n--) {
      int x;
      cin>>x;

      if(s.find(x)!=s.end()) s.erase(x);
      else s.insert(x);
      int c=s.size();
      if (s.size()>m) m=s.size();
    }

    cout << m << endl;
  }
}
