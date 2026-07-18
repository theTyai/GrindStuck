class Solution {
public:
    int f(vector<int>& arr, int c){
        int d=1, w=0;
        for(int x:arr){
            if(w+x>c) d++, w=x;
            else w+=x;
        }
        return d;
    }
    int shipWithinDays(vector<int>& weights, int days) {
        int l=*max_element(weights.begin(), weights.end()), r=accumulate(weights.begin(), weights.end(), 0);
        while(l<r){
            int m=(l+r)/2, a=f(weights, m);
            if(a<=days) r=m;
            else l=m+1;
        }
        return l;
    }
};
