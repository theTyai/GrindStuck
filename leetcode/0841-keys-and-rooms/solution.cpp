
class Solution {
public:
    void dfs(int i, vector<vector<int>>& rooms, unordered_set<int>& v) {
        v.insert(i);
        for (int k:rooms[i]) if(v.find(k) == v.end()) dfs(k, rooms, v);
    }

    bool canVisitAllRooms(vector<vector<int>>& rooms) {
        unordered_set<int> v;
        dfs(0, rooms, v);
        return v.size() == rooms.size();
    }
};
