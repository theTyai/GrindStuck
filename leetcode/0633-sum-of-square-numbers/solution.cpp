class Solution {
public:
    bool judgeSquareSum(int c) {
        unordered_set<long long> s;
        for(long long i=0; i*i<=c; i++) {
            long long sq=i*i;
            if(s.count(c-sq))  return true;
            if(2*i*i==c) return true;
            s.insert(sq);
        }
        return false;
    }
};
