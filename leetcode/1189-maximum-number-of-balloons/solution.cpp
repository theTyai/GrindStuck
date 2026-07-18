class Solution {
public:
    int maxNumberOfBalloons(string s) {
        vector<int> cnt(26, 0);
        for(char c:s) cnt[c-'a']++;

        return min({
            cnt['b'-'a'],
            cnt['a'-'a'],
            cnt['l'-'a']/2,
            cnt['o'-'a']/2,
            cnt['n'-'a']
        });
    }
};
