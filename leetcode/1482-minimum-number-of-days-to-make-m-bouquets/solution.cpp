class Solution {
public:
    bool can(vector<int>& f, int d, int m, int k){
        int b=0, c=0;
        for(int x:f){
            if(x<=d) c++;
            else{
                b+=c/k;
                c=0;
            }
        }
        b+=c/k;
        return b>=m;
    } 
    int minDays(vector<int>& bloomDay, int m, int k) {
        if((long long)m*k>bloomDay.size()) return -1;
        int l=*min_element(bloomDay.begin(), bloomDay.end()), r=*max_element(bloomDay.begin(), bloomDay.end()), a=-1;
        while(l<=r){
            int md=(l+r)/2;
            if(can(bloomDay, md, m, k)) a=md, r=md-1;
            else l=md+1;
        }
        return a;
    }
};
