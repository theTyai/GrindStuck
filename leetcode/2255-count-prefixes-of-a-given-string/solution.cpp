class Solution {
public:
    int countPrefixes(vector<string>& words, string s) {
        int c=0;
        for(int i=0; i<words.size(); i++) {
            string a=words[i];
            if(s.substr(0, a.length())==a) c++;
        }
        return c;
    }
};
