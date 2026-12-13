class Solution{
	int d(char a,char b){
		int x=abs(a-b);
		return min(x,10-x);
	}
public:
	int minRotations(int n,string s){
		int tot=d('0',s[0]);
		for(int i=1;i<n;++i)tot+=d(s[i-1],s[i]);
		int ans=min(tot,tot-d('0',s[0])+d('0',s[n-1]));
		for(int i=1;i<n;++i)ans=min(ans,tot-d(s[i-1],s[i])+d(s[i-1],s[n-1]));
		return ans;
	}
};
