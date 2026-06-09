class Solution {
public:
    int digitFrequencyScore(int n) {
        unordered_map<int, int> mp;
        while(n!=0)
            {
                mp[n%10]++;
                n/=10;
            }
        int s=0;
        for(auto &p:mp) s+=p.first*p.second;
        return s;
    }
};
