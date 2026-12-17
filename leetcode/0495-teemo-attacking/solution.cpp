class Solution {
public:
  int findPoisonedDuration(vector<int>& timeSeries,int duration) {
    int mx=*max_element(timeSeries.begin(),timeSeries.end());
    vector<int> d(mx+duration+1,0);

    for(int x:timeSeries){
      d[x]++;
      d[x+duration]--;
    }

    int c=0,s=0;
    for(int x:d){
      s+=x;
      if(s>0) c++;
    }

    return c;
  }
};