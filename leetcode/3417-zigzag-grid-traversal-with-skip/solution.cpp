class Solution {
public:
    vector<int> zigzagTraversal(vector<vector<int>>& grid) {
        vector<int> ans;
        int r = grid.size(), c = grid[0].size();
        int count = 0;

        for (int i = 0; i < r; i++) {
            if (i % 2 == 0) {
                for (int j = 0; j < c; j++) {
                    if (count % 2 == 0)
                        ans.push_back(grid[i][j]);
                    count++;
                }
            }
            else {
                for (int j = c - 1; j >= 0; j--) {
                    if (count % 2 == 0)
                        ans.push_back(grid[i][j]);
                    count++;
                }
            }
        }
        return ans;
    }
};
