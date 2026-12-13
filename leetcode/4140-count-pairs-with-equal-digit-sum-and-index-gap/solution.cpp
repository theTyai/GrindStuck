class Solution {
public:
    int digitSum(int n){
        int s=0;
        while(n>0){
            s+=n%10;
            n/=10;
        }
        return s;
    }

    long long countPairs(vector<int>&a,int d){
        int n=a.size();
        map<int,vector<int>>mp;
        for(int i=0;i<n;i++){
            int s=digitSum(a[i]);
            mp[s].push_back(i);
        }
        long long ans=0;
        for(auto &p:mp){
            vector<int>&v=p.second;
            int j=0;
            for(int i=0;i<v.size();i++){
                while(j<v.size()&&v[j]-v[i]<d) j++;
                ans+=v.size()-j;
            }
        }
        return ans;
    }
};
