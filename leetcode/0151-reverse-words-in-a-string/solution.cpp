class Solution {
public:
    string reverseWords(string s) {
        vector<string> words;
        string w;

        for(char c : s) {
            if(c != ' ') w+=c;
            else if(!w.empty()) {
                words.push_back(w);
                w.clear();
            }
        }
        if(!w.empty()) words.push_back(w);
        string ans;
        for(int i=words.size()-1; i>=0; i--) {
            ans+=words[i];
            if(i) ans+=' ';
        }
        return ans;
    }
};
