#include <iostream>
#include <vector>

using namespace std;

#define int long long

// f[N][X][i] = S_d(X-1) * C(N,i)
// d = N - i
// S_k(n) = 2^k + 3^k + 4^k... n^k = 1 / (k+1) * ∑(j=0 -> k) C(k+1, j) * B_j * n^(k+1-j)
// B_m = − 1 / (m+1) * ∑(j=0 -> m-1) C(m+1, j) * B_j
// C(n, m) = n! / (m!(n-m)!)

// don't count this as an achievment
// the implementation for the sum S_k(n)
// wasn't me at all, that math is too complex for me
// but I could understand it after reviewing it

const int MOD = 202220233; // prime -> gcd(MOD, k) = 1
const int MAX_N = 1001;
const int MAX_D = 1000;

vector<vector<int> > C(MAX_N+1, vector<int>(MAX_N+1, 0));
vector<int> inv(MAX_N+2, 0);
vector<int> B(MAX_D+1, 0);

int pot(int a, int b) {
  if (b == 0) return 1;
  int x = pot(a, b/2) % MOD;
  if (b % 2 == 0) return x * x % MOD;
  else return x * x % MOD * a % MOD;
}

void init() {
  // Combinations
  for (int n=0; n<=MAX_N; n++) {
    C[n][0] = 1;
    if (n>0) {
      for (int k=1; k<n; k++) {
        C[n][k] = (C[n-1][k-1] + C[n-1][k]) % MOD;
      }
      C[n][n] = 1;
    }
  }

  // Modular inverses
  inv[1] = 1;
  for (int i=2; i<=MAX_N+1; i++) {
    inv[i] = (MOD - (MOD/i) * inv[MOD%i] % MOD) % MOD; // = pot(i, MOD-2)
    if (inv[i] < 0) inv[i] += MOD; 
  }

  // Bernoulli numbers
  B[0] = 1;
  for (int m=1; m<=MAX_D; m++) {
    int sum = 0;
    for (int j=0; j<m; j++) {
      sum = (sum + C[m+1][j] * B[j]) % MOD;
    }
    B[m] = (MOD - sum) * inv[m+1] % MOD;
    if (B[m] < 0) B[m] += MOD;
  }
}

void solve() {
  int N, X; cin >> N >> X;
  X %= MOD;

  if (N == 1) {
    cout << X << '\n';
    return;
  }

  vector<int> power(MAX_D+2);
  power[0] = 1;
  for (int expo=1; expo<=MAX_D+1; expo++) {
    power[expo] = power[expo-1] * X % MOD;
  }

  vector<int> F(N, 0); // F_i = S_i(X-1)
  for (int d=1; d<=N-1; d++) {
    int sum_val = 0;
    for (int j=0; j<=d; j++) {
      int term = C[d+1][j] * B[j] % MOD;
      term = term * power[d+1 - j] % MOD;
      sum_val = (sum_val + term) % MOD;
    }
    F[d] = sum_val * inv[d+1] % MOD;
    if (F[d] < 0) F[d] += MOD;
  }

  for (int i=1; i<=N-1; i++) {
    int d = N - i;
    cout << F[d] * C[N][i] % MOD << " ";
  }
  cout << X << '\n';
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  init();

  int T; cin >> T;
  while (T--) solve();
  return 0;
}