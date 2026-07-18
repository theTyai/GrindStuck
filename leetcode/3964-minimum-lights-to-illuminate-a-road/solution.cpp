class Solution {
public:
    int minLights(vector<int>& lights) {
        int n=lights.size();
        vector<int> d(n + 1);
        for(int i=0; i<n; i++) {
            if(lights[i]) {
                int l=max(0, i-lights[i]), r=min(n-1, i+lights[i]);
                d[l]++;
                d[r+1]--;
            }
        }
        vector<int> c(n);
        int s=0;
        for(int i=0; i<n; i++) {
            s+=d[i];
            c[i]=(s>0);
        }
        int ans=0;
        for(int i=0; i<n;) {
            if(!c[i]) ans++, i+=3;
            else i++;
        }
        return ans;
    }
};
