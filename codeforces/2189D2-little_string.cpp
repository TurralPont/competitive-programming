#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define int long long

const int MOD = 1e9+7;

void solve(){
    int N, C; cin >> N >> C;
    string w; cin >> w;

    if (w[0] == '0' || w[N-1] == '0'){
        cout << "-1\n";
        return;
    }

    if (w[0] == '?'){
        w[0] = '1';
    }

    if (w[N-1] == '?'){
        w[N-1] = '1';
    }

    int res=1, divs=1; // divs -> f(N) mod C
    for (int i=0; i<N-1; ++i){
        if (w[i] == '0'){
            res = res * i % MOD;
            divs = divs * i % C;
        } else if (w[i] == '1') {
            res = res * 2 % MOD;
            divs = divs * 2 % C;
        }
    }

    if (divs == 0) {
        cout << "-1\n";
        return;
    }

    for (int i=2; i<N-1; i+=2){
        if (w[i] == '?'){
            res = res * 2 % MOD;
            divs = divs * 2 % C;
        }
    }

    if (divs == 0) {
        cout << "-1\n";
        return;
    }

    for (int i=N/2 * 2 - 1; i>1; i-=2){ // if w_i = '?' its x1
        if (w[i] == '?'){
            if (divs*2 % C == 0){
                res = res * i % MOD;
                divs = divs * i % C;
            } else {
                res = res * 2 % MOD;
                divs = divs * 2 % C;
            }
        }
    }

    if (divs == 0) {
        cout << "-1\n";
        return;
    }

    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}