#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

#define int long long

const int MOD = 998244353;

int pot(int a, int b){
    if (b == 0) return 1;

    int x = pot(a, b/2);
    if (b % 2 == 0){
        return x*x % MOD;
    } else {
        return x*x % MOD * a % MOD;
    }
}

void solve(){
    int N, M, K, Q; cin >> N >> M >> K >> Q;

    unordered_map<int, int> rows, cols;
    for (int i=0; i<Q; ++i){
        int x, y; cin >> x >> y;
        --x; --y;

        rows[x] = cols[y] = i+1;
    }

    int minR=Q, minC=Q;
    for (auto [ix, r] : rows) minR = min(r, minR);
    for (auto [ix, c] : cols) minC = min(c, minC);

    if ((int)rows.size() < N) minR = 0;
    if ((int)cols.size() < M) minC = 0;

    vector<bool> counted(Q+1, true);
    counted[0] = false;

    int exp=0;
    for (auto [ix, r] : rows){
        if (r >= minC){
            exp += counted[r];
            counted[r] = false;
        }
    }
    for (auto [ix, c] : cols){
        if (c >= minR){
            exp += counted[c];
            counted[c] = false;
        }
    }

    int res = pot(K, exp);
    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}