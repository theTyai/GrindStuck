class Solution {
public:
    long long maxRatings(vector<vector<int>>& u) {
        int m=u.size(),n=u[0].size();
        if(n==1){
            long long a=0;
            for(int i=0;i<m;++i)a+=u[i][0];
            return a;
        }
        long long s=0;
        int mv=INT_MAX,ms=INT_MAX;
        for(int i=0;i<m;++i){
            sort(u[i].begin(),u[i].end());
            s+=u[i][1];
            if(u[i][0]<mv)mv=u[i][0];
            if(u[i][1]<ms)ms=u[i][1];
        }
        return s-(ms-mv);
    }
};
