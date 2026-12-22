#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

void solve() {
    int n;
    if (!(cin >> n)) return;
    
    vector<int> d(n);
    int max_val = 0;
    
    for (int i = 0; i < n; i++) {
        cin >> d[i];
        // If the goal is to find max(d[i] + i)
        if (d[i] + i > max_val) {
            max_val = d[i] + i;
        }
    }
    
    cout << max_val << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        solve();
    }
    return 0;
}
