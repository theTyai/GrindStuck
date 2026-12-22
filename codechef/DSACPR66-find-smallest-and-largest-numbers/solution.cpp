pair<int, int> findMinMax(int n, const vector<int>& arr) {
  int mx=arr[0], mn=arr[0];
  for(int x:arr) mx=max(x,mx), mn=min(mn, x);
  return{mn, mx};
}
