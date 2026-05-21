#include <cmath>
class Solution {
public:
  int countKthRoots(int l, int r, int k) {
      if(k==1) return r-l+1;
    int c=0,b=round(pow(l,1.0/k));
    if(pow(b,k)<l) b++;
    for(long long p=pow(b,k); p<=r; b++,p=pow(b,k)) c++;
    return c;
  }
};
