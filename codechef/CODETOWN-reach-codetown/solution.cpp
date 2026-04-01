#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

bool is_vowel(char &c)
{
  if(c=='A'||c=='E'||c=='I'||c=='O'||c=='U') return true;
  return false;
}
int main() {
  int t;
  cin>>t;
  while(t--)
  {
    string ans="CODETOWN";
    string d;
    cin>>d;
    bool np=false;
    for(int i=0; i<ans.size(); i++)
    {
      char a=ans[i], b=d[i];
      if(is_vowel(a)!=is_vowel(b)){np=true; break;}
    }
    cout<<(np?"NO":"YES")<<endl;
  }
}
