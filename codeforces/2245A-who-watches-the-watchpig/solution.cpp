#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin>>t;
    while(t--){
        int n,k;
        string s;
        cin>>n>>k>>s;

        if(2*k>n){
            cout<<-1<<"\n";
            continue;
        }

        int ans=0;
        for(int i=0;i<k;i++)
            ans+=(s[i]=='L');

        for(int i=n-k;i<n;i++)
            ans+=(s[i]=='R');

        cout<<ans<<"\n";
    }
}
