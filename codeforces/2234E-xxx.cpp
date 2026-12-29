#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

const int MOD = 1e9 + 7;
const int MAX = 5e5 + 5;

int fact[MAX], invFact[MAX];

int pot(int a, int b){
    if (b == 0) return 1;

    int x = pot(a, b/2);
    if (b % 2 == 0){
        return x*x % MOD;
    } else {
        return x*x % MOD * a % MOD;
    }
}

void init(){
    fact[0] = 1;
    for (int i = 1; i < MAX; ++i){
        fact[i] = fact[i-1] * i % MOD;
    }

    invFact[MAX-1] = pot(fact[MAX-1], MOD-2);
    for (int i = MAX - 2; i >= 0; --i){
        invFact[i] = invFact[i+1] * (i+1) % MOD;
    }
}

int C(int n, int m){
    if (m < 0 || m > n) return 0;
    return fact[n] * invFact[m] % MOD * invFact[n-m] % MOD;
}

int f(int l, int r, vector<int> & a){
    if (l > r) return 1;

    int d = r-l+1;
    int m = -1;

    for (int i=0; l+i <= r; ++i){
        if (a[l+i] == (i+1) * (d-i)){
            m = l+i;
            break;
        }

        if (a[r-i] == (i+1)*(d-i)){
            m = r-i;
            break;
        }
    }

    if (m == -1) return 0;

    int f1 = f(l, m-1, a);
    int f2 = f(m+1, r, a);

    int left = m-l;
    int c = C(d-1, left);

    return f1 * f2 % MOD * c % MOD;
}

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    int res = f(0, N-1, a);
    cout << res % MOD << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    init();

    int T; cin >> T;
    while(T--) solve();
    return 0;
}