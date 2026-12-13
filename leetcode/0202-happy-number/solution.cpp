class Solution {
public:
    int ds(int n) {
        int sum=0, tmp;
        while(n){
            tmp=n%10;
            sum+=tmp*tmp;
            n/=10;
        }
        return sum;
    }

    bool isHappy(int n) {
        unordered_set<int> s;
        while(n!=1){
            if(s.count(n)) return false;
            s.insert(n);
            n=ds(n);
        }
        return true;
    }
};
