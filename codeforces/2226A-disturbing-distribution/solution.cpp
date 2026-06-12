#include <bits/stdc++.h>
using namespace std;

#define ll long long

const ll MOD = 676767677;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<int> a(n);

        for (int &x : a)
            cin >> x;

        ll ans = 0;

        int lastNonOne = -1;

        for (int i = 0; i < n; i++) {
            if (a[i] > 1) {
                ans += a[i];
                lastNonOne = i;
            }
        }

        bool extraOneGroup = false;

        for (int i = lastNonOne + 1; i < n; i++) {
            if (a[i] == 1) {
                extraOneGroup = true;
                break;
            }
        }

        if (extraOneGroup)
            ans += 1;

        cout << ans % MOD << '\n';
    }

    return 0;
}
