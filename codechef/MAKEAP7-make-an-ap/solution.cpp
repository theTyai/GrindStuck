#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0)return a;return gcd(b,a%b);}

int main(){
	int t;
	cin>>t;
	while(t--){
		int n;
		cin>>n;
		vector<ll>a(n);
		for(auto &x:a) cin>>x;
		ll d=0;
		for(int i=1;i<n;i++) d=gcd(d,a[i]-a[i-1]);
		ll tot=(a[n-1]-a[0])/d+1;
		cout<<tot-n<<endl;
	}
}
