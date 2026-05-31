#include <vector>
#include <numeric>

using namespace std;

class Solution {
    struct DSU {
        vector<int> parent;
        DSU(int n) {
            parent.resize(n);
            iota(parent.begin(), parent.end(), 0);
        }
        int find(int i) {
            if (parent[i] == i) return i;
            return parent[i] = find(parent[i]);
        }
        bool unite(int i, int j) {
            int root_i = find(i);
            int root_j = find(j);
            if (root_i != root_j) {
                parent[root_i] = root_j;
                return true;
            }
            return false;
        }
    };

public:
    vector<int> numOfIslands(int n, int m, vector<vector<int>>& operators) {
        vector<int> result;
        vector<vector<bool>> grid(n, vector<bool>(m, false));
        DSU dsu(n * m);
        int islandCount = 0;

        int dr[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};

        for (auto& op : operators) {
            int r = op[0], c = op[1];

            if (grid[r][c]) {
                result.push_back(islandCount);
                continue;
            }

            grid[r][c] = true;
            islandCount++;

            for (int i = 0; i < 4; ++i) {
                int nr = r + dr[i], nc = c + dc[i];
                if (nr >= 0 && nr < n && nc >= 0 && nc < m && grid[nr][nc]) {
                    if (dsu.unite(r * m + c, nr * m + nc)) {
                        islandCount--;
                    }
                }
            }
            result.push_back(islandCount);
        }
        return result;
    }
};
