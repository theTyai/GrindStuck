class Solution {
public:
    int getLength(vector<int>& nums){
        int n=nums.size(),ans=1;
        for(int i=0;i<n;i++){
            unordered_map<int,int> f,c;
            int m=0,d=0;
            for(int j=i;j<n;j++){
                int x=nums[j], o=f[x];
                if(o) c[o]--;
                else d++;
                f[x]++;
                c[o+1]++;
                m=max(m,o+1);
                int l=j-i+1;
                if(l==1||d==1){ans=max(ans,l); continue;}
                if(m&1) continue;
                int h=m/2;
                if(c[h]&&c[h]+c[m]==d) ans=max(ans,l);
            }
        }
        return ans;
    }
};
