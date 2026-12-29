#include <iostream>
#include <vector>
using namespace std;

const int MOD = 202220233;
const int max_n = 1001;
const int max_d = 1000;

vector<vector<long long> > C(max_n+1, vector<long long>(max_n+1, 0));
vector<long long> inv(max_n+2, 0);
vector<long long> B(max_d+1, 0);

int main() {
    for (int n=0; n<=max_n; n++) {
        C[n][0] = 1;
        if (n>0) {
            for (int k=1; k<n; k++) {
                C[n][k] = (C[n-1][k-1] + C[n-1][k]) % MOD;
            }
            C[n][n] = 1;
        }
    }

    inv[1] = 1;
    for (int i=2; i<=max_n+1; i++) {
        inv[i] = (MOD - (MOD/i) * inv[MOD%i] % MOD) % MOD;
        if (inv[i] < 0) inv[i] += MOD;
    }

    B[0] = 1;
    for (int m=1; m<=max_d; m++) {
        long long sum = 0;
        for (int j=0; j<m; j++) {
            sum = (sum + C[m+1][j] * B[j]) % MOD;
        }
        B[m] = (MOD - sum) * inv[m+1] % MOD;
        if (B[m] < 0) B[m] += MOD;
    }

    int Q;
    cin >> Q;

    while (Q--) {
        int N;
        long long X;
        cin >> N >> X;
        X %= MOD;
        vector<long long> power(max_d+2);
        power[0] = 1;
        for (int expo=1; expo<=max_d+1; expo++) {
            power[expo] = power[expo-1] * X % MOD;
        }

        vector<long long> F(N, 0);

        for (int d=1; d<=N-1; d++) {
            long long sum_val = 0;
            for (int j=0; j<=d; j++) {
                long long term = C[d+1][j];
                term = term * B[j] % MOD;
                term = term * power[d+1 - j] % MOD;
                sum_val = (sum_val + term) % MOD;
            }
            F[d] = sum_val * inv[d+1] % MOD;
            if (F[d] < 0) F[d] += MOD;
            if (F[d] >= MOD) F[d] -= MOD;
        }

        for (int i=1; i<=N-1; i++) {
            int d = N - i;
            cout << F[d] * C[N][i] % MOD << " ";
        }

        cout << X % MOD << '\n';
    }

    return 0;
}