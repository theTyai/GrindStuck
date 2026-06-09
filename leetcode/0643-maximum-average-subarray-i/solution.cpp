class Solution {
public:
    double findMaxAverage(vector<int>& nums, int k) {
        int l = 0, r = k - 1;

        double s = 0;

        for(int i = l; i <= r; i++)
            s += nums[i];

        double m = s;

        r++;

        while(r < nums.size())
        {
            s -= nums[l];
            l++;

            s += nums[r];

            m = max(m, s);

            r++;
        }

        return m / k;
    }
};
