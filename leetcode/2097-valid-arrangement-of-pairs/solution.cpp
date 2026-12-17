
class Solution {
public:
    void dfs(int n, unordered_map<int, vector<int>>& adj, vector<int>& ans) {
        while (!adj[n].empty()) {
            int f=adj[n].back();
            adj[n].pop_back();
            dfs(f, adj, ans);
        }
        ans.push_back(n);
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> ind, outd;
        for (auto &p:pairs) adj[p[0]].push_back(p[1]), outd[p[0]]++, ind[p[1]]++;

        int s=pairs[0][0];
        for(auto &e:outd){
            int n=e.first;
            if(outd[n]-ind[n]==1){
                s=n;
                break;
            }
        }

        vector<int> pth;
        dfs(s, adj, pth);
        reverse(pth.begin(), pth.end());
        vector<vector<int>> ans;
        for(int i=0; i<pth.size()-1; i++) ans.push_back({pth[i], pth[i+1]});
        return ans;
    }
};
