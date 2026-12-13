class Solution{
public:
	int minRotations(string s){
		int r=0,p=0,v;
		for(char c:s){
			r+=min(abs(p-c+'0'),10-abs(p-c+'0'));
			p=c-'0';
		}
		return r;
	}
};
