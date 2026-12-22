#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}
void fast_io() {ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);}

int main() {
	fast_io();
	int t;
	cin>>t;
	while(t--){
		int n;
		cin>>n;
		unordered_map<int, int> mp;
		vector<int> d(n);
		for(int &x:d){
			cin>>x;
			mp[x]++;
		}
		int dup=0, sng=0;
		for(auto &p:mp){
			if(p.second>1) dup+=p.second;
			else sng++;
		}
		if(sng>=2) dup+=2;
		else if(sng==1) dup+=1;

		cout<<dup<<endl;
	}
}
