class Solution {
public:
    vector<bool> transformStr(string s, vector<string>& strs) {
        vector<int> mp(2, 0); 
        for(char c:s) mp[c-'0']++;
        vector<bool> ans;        
        for(string a:strs){
            vector<int> t(3, 0); 
            for(char c:a){
                if(c=='?') t[2]++; 
                else t[c-'0']++;
            }
            if(t[0]>mp[0] || t[1]>mp[1]) {
                ans.push_back(false);
                continue;
            }
            
            int nz=mp[0]-t[0];
            if(nz<0 || nz>t[2]) {
                ans.push_back(false);
                continue;
            }
            
            bool p=true;
            int cz=0, oz=0, f=0;
            
            for(int i=0; i<s.length(); i++) {
                if(s[i]=='0') oz++;
                if(a[i]=='0') cz++;
                else if(a[i]=='?'){
                    if(f<nz) cz++, f++;
                }
                if(cz<oz){
                    p=false;
                    break;
                }
            }
            ans.push_back(p);
        }
        return ans;
    }
};
