class Solution {
public:
    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
        if(obstacleGrid[0][0]==1) return 0;
        int m=obstacleGrid.size(), n=obstacleGrid[0].size();
        vector<vector<int>> d(m, vector<int> (n,0));
        d[0][0]=1;
        for(int i=0; i<m; i++){
            for(int j=0; j<n; j++){
                if(i==0 && j==0) continue;
                if(obstacleGrid[i][j]==1) continue;
                if(i>0) d[i][j]+=d[i-1][j];
                if(j>0) d[i][j]+=d[i][j-1];
            }
        }
        return d[m-1][n-1];
    }
};