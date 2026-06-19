class Solution {
public:
    int getXORSum(vector<int>& arr1, vector<int>& arr2) {
        int a1=0,a2=0;
        for(int x:arr1) a1^=x;
        for(int x:arr2) a2^=x;
        return a1&a2;
    }
};
