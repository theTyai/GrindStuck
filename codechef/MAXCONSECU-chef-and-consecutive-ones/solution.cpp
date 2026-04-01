int findMaxConsecutiveOnes(vector<int>& nums) {
    int m=INT_MIN,c=0;
    for(int x:nums)
    {
      if(x==1) c++;
      else {m=max(c,m);c=0;}
    }
    m=max(c,m);
    return m;
    
}
