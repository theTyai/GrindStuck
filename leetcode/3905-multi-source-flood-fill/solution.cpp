class Solution {
public:
  vector<vector<int>> colorGrid(int n, int m, vector<vector<int>>& src) {
    sort(src.begin(), src.end(), [](auto& a, auto& b){ return a[2] > b[2]; });
    vector<vector<int>> r(n, vector<int>(m, 0));
    vector<pair<int, int>> q;
    for(auto& s : src) {
      if(!r[s[0]][s[1]]) {
        r[s[0]][s[1]] = s[2];
        q.push_back({s[0], s[1]});
      }
    }
    int d[] = {-1, 0, 1, 0, -1};
    while(q.size()) {
      vector<pair<int, int>> t;
      for(auto [i, j] : q) {
        for(int k=0; k<4; ++k) {
          int x = i + d[k], y = j + d[k+1];
          if(x >= 0 && x < n && y >= 0 && y < m && !r[x][y]) {
            r[x][y] = r[i][j];
            t.push_back({x, y});
          }
        }
      }
      q = move(t);
    }
    return r;
  }
};
