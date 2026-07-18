class Solution {
public:
    int maximumUnits(vector<vector<int>>& boxTypes, int truckSize) {
        sort(boxTypes.begin(), boxTypes.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1]>b[1];
        });
        int c=0, s=0;
        for(auto& p:boxTypes){
            if(c+p[0]<=truckSize){
                c+=p[0];
                s+=p[0]*p[1];
            }else{
                s+=(truckSize-c)*p[1];
                break;
            }
        }
        return s;
    }
};
