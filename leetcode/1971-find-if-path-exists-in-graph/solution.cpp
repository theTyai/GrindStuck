class Solution {
    bool dfs(int n, int d, unordered_map<int, vector<int>>& adj, unordered_set<int>& v){
        if(n==d) return true;
        v.insert(n);
        for(int vtx:adj[n]){
            if(v.find(vtx)==v.end()){
                if(dfs(vtx, d, adj,v)) return true;
            }
        }
        return false;
    }
public:
    bool validPath(int n, vector<vector<int>>& edges, int source, int destination) {
        unordered_map<int, vector<int>> adj;
        for(auto& e:edges) adj[e[0]].push_back(e[1]), adj[e[1]].push_back(e[0]);
        unordered_set<int> v;
        return dfs(source, destination, adj, v);
    }
};