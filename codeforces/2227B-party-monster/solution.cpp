#include <iostream>
#include <string>
#include <vector>

/**
 * Problem Logic:
 * A regular bracket sequence (RBS) must have an equal number of '(' and ')'.
 * If the total counts are equal, we can always choose a substring to remove 
 * such that the remaining characters can be reinserted to form a valid RBS.
 * If the counts are unequal, no amount of reinsertion can create an RBS.
 */

void solve() {
    int n;
    std::cin >> n;
    std::string s;
    std::cin >> s;

    int open_count = 0;
    int close_count = 0;

    for (char c : s) {
        if (c == '(') {
            open_count++;
        } else {
            close_count++;
        }
    }

    if (open_count == close_count) {
        std::cout << "YES" << std::endl;
    } else {
        std::cout << "NO" << std::endl;
    }
}

int main() {
    // Optimize I/O operations
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t;
    std::cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
