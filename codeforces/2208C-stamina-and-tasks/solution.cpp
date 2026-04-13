#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0)return a;return gcd(b,a%b);}

int main()
{
	int t;
	cin>>t;
	while(t--)
	{
		int n;
		cin>>n;
		vector<pair<int,int>> v(n);
		for(int i=0;i<n;i++) cin>>v[i].first>>v[i].second;
		double ans=0;
		for(int i=n-1;i>=0;i--)
		{
			double c=(double)v[i].first, p=(double)v[i].second/100.0;
			ans=max(ans, c+(1.0-p)*ans);
		}
		cout<<fixed<<setprecision(10)<<ans<<endl;
	}
	return 0;
}
