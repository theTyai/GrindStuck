#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

bool is_vowel(char &c)
{
  if(c=='a'||c=='e'||c=='i'||c=='o'||c=='u') return true;
  return false;
}
int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n;
    string d;
    cin>>n; cin>>d;
    bool cont=false;
    for(int i=0; i<n; i++)
    {
      if(!is_vowel(d[i]) &&!is_vowel(d[i+1])&&!is_vowel(d[i+2])&&!is_vowel(d[i+3])&&i+3<n) {cont=true; break;}
    }
    cout<<(cont?"NO":"YES")<<endl;
  }
}
