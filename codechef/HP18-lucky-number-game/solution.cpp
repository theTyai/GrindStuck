#include <bits/stdc++.h>
using namespace std;
#define ll long long

void solve() {
    int n;
    ll a, b;
    cin >> n >> a >> b;
    int count_bob = 0;
    int count_alice = 0;
    int count_both = 0;

    for (int i = 0; i < n; i++) {
        ll val;
        cin >> val;
        bool b_div = (val % a == 0);
        bool a_div = (val % b == 0);

        if (b_div && a_div) {
            count_both++;
        } else if (b_div) {
            count_bob++;
        } else if (a_div) {
            count_alice++;
        }
    }

    if (count_both == 0) {
        if (count_bob > count_alice) cout << "BOB" << endl;
        else cout << "ALICE" << endl;
    } else {
        if (count_bob >= count_alice) cout << "BOB" << endl;
        else cout << "ALICE" << endl;
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
