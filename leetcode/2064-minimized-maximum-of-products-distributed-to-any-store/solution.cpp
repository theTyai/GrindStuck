class Solution {
public:
    bool f(vector<int>& arr, int d, int n){
        int s=0;
        for(int x:arr) s+=(x+d-1)/d;
        return s<=n;
    }
    int minimizedMaximum(int n, vector<int>& quantities) {
        int l=0, r=*max_element(quantities.begin(), quantities.end()), a=r;
        while(l<=r){
            int m=(l+r)/2;
            if(m==0){l=1; continue;}
            if(f(quantities, m, n)) a=m, r=m-1;
            else l=m+1;
        }
        return a;
    }
};
