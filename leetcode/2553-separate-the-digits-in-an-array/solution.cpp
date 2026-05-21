class Solution {
public:
    vector<int> separateDigits(vector<int>& nums) {
        vector<int> ans;

        for(int num: nums) {
            vector<int> a;
            while(num) {
                a.push_back(num % 10);
                num /= 10;
            }

            for(auto it = a.rbegin(); it != a.rend(); it++)
                ans.push_back(*it);
        }

        return ans;
    }
};
