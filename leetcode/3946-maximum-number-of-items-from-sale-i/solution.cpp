class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n=items.size();
        vector<int> factor(n, 0);
        for(int i=0; i<n; ++i) for(int j=0; j<n; ++j) if(i!=j&&(items[j][0]%items[i][0]==0)) factor[i]++;
        vector<int> m_items(budget + 1, 0);
        for (int i=0; i<n; ++i) {
            int c=items[i][1], reward=1+factor[i];
            vector<int> next=m_items;
            for(int w=budget; w>=c; --w) next[w]=max(next[w], m_items[w-c]+reward);
            for (int w=c; w<=budget; ++w) next[w]=max(next[w], next[w-c]+1);
            m_items=next;
        }
        int ans=0;
        for(int x:m_items) ans=max(ans, x);
        return ans;
    }
};
