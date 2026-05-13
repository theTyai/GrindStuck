class Solution {
public:
    static const long long MOD = 1e9 + 7;

    // function to count primes using sieve
    int countPrimes(int n) {
        vector<bool> prime(n + 1, true);
        prime[0] = prime[1] = false;

        int count = 0;

        for (int i = 2; i <= n; i++) {
            if (prime[i]) {
                count++;
                for (int j = 2 * i; j <= n; j += i) {
                    prime[j] = false;
                }
            }
        }
        return count;
    }

    long long fact(long long x) {
        long long res = 1;
        for (long long i = 2; i <= x; i++) {
            res = (res * i) % MOD;
        }
        return res;
    }

    int numPrimeArrangements(int n) {
        int p = countPrimes(n);
        int np = n - p;

        long long ans = (fact(p) * fact(np)) % MOD;
        return (int)ans;
    }
};
