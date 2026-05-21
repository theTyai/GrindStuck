class Solution {
public:
    int longestCommonPrefix(vector<int>& arr1, vector<int>& arr2) {
        unordered_set<string> prefixes;
        for(int x : arr1) {
            string s=to_string(x), p="";
            for(char c:s) {
                p+=c;
                prefixes.insert(p);
            }
        }
        int ans=0;
        for(int x:arr2) {
            string s=to_string(x), p="";
            for(char c:s) {
                p+=c;
                if(prefixes.count(p)) ans=max(ans, (int)p.size());
            }
        }

        return ans;
    }
};
