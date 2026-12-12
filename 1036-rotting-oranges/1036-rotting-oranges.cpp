
class Solution {
public:
  int orangesRotting(vector<vector<int>>& grid) {
    queue<pair<int,int>> q,nxtq;
    int r=grid.size(),c=grid[0].size(),m=0;
    for(int i=0;i<r;i++) for(int j=0;j<c;j++) if(grid[i][j]==2) q.push({i,j});
    while(!q.empty()){
      while(!q.empty()){
        auto [x,y]=q.front();
        q.pop();
        int dx[]={-1,1,0,0}, dy[]={0,0,-1,1};
        for(int k=0;k<4;k++){
          int nx=x+dx[k],ny=y+dy[k];
          if(nx>=0 && nx<r && ny>=0 && ny<c && grid[nx][ny]==1){
            grid[nx][ny]=2;
            nxtq.push({nx,ny});
          }
        }
      }
      if(!nxtq.empty()) m++;
      swap(q,nxtq);
    }
    for(int i=0;i<r;i++) for(int j=0;j<c;j++) if(grid[i][j]==1) return -1;
    return m;
  }
};
