class Solution {
public:
    vector<vector<int>> shiftGrid(vector<vector<int>>& grid, int k) {
        int r=grid.size(), c=grid[0].size();
        k%=(r*c);
        while (k--) {
            vector<int> a;
            for(int i=0; i<r; i++) a.push_back(grid[i][c - 1]);
            for(int i=0; i<r; i++) for (int j=c-1; j>0; j--)  grid[i][j]=grid[i][j-1];
            
            int last=a[r-1];
            for(int i=r-1; i>0; i--) a[i]=a[i-1];
            a[0]=last;
            for(int i=0; i<r; i++) grid[i][0]=a[i];
        }

        return grid;
    }
};
