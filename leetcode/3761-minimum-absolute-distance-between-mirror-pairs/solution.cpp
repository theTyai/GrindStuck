class Solution {
public:
    int minMirrorPairDistance(vector<int>& nums) {
        unordered_map<int, int> pos;
        int m=INT_MAX, n=nums.size();
        for (int i=0; i<n; ++i) {
            if (pos.count(nums[i])) m=min(m, i-pos[nums[i]]);
            int reversed = 0, temp = nums[i];
            while (temp > 0) {
                reversed = reversed * 10 + (temp % 10);
                temp /= 10;
            }
            pos[reversed] = i;
        }
        return (m == INT_MAX) ? -1 : m;
    }
};
