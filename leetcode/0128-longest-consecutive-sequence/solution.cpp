class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        if(nums.size()==0) return 0;
        unordered_set<int> st;
        for(int x:nums) st.insert(x);
        int m=1;
        for(auto x:st){
            if(st.find(x-1)==st.end()){
                int c=1, d=x;
                while(st.find(d+1)!=st.end()) d++, c++;
                m=max(m,c);
            }
        }
        return m;
    }
};
