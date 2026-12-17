class Solution {
public:
  string countOfAtoms(string formula) {
    map<string,int> mp;
    stack<vector<pair<string,int>>> st;
    st.push({});
    for(int i=0;i<formula.size();i++){
      char c=formula[i];
      if(c=='(') st.push({});
      else if(c==')'){
        int n=0;
        while(i+1<formula.size() && isdigit(formula[i+1])) n=n*10+(formula[++i]-'0');
        if(n==0) n=1;
        auto v=st.top();
        st.pop();
        for(auto x:v) if(st.size()>1) st.top().push_back({x.first,x.second*n}); else mp[x.first]+=x.second*n;
      }
      else if(isupper(c)){
        string el="";
        el+=c;
        while(i+1<formula.size() && islower(formula[i+1])) el+=formula[++i];
        int n=0;
        while(i+1<formula.size() && isdigit(formula[i+1])) n=n*10+(formula[++i]-'0');
        if(n==0) n=1;
        if(st.size()>1) st.top().push_back({el,n}); else mp[el]+=n;
      }
    }
    string ans="";
    for(auto x:mp){
      ans+=x.first;
      if(x.second>1) ans+=to_string(x.second);
    }
    return ans;
  }
};