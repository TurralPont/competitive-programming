#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define int long long

const int MOD = 998244353;
const int MAX_N = 2e5+67;

int inv[MAX_N];
int pot2[MAX_N];

int pot(int a, int b){
    if (b == 0) return 1;

    int x = pot(a, b/2);
    if (b%2==0){
        return x*x %MOD;
    } else {
        return x*x %MOD *a %MOD;
    }
}

void init(){
    inv[1] = 1;
    pot2[0] = 1; pot2[1] = 2;
    for (int i=2; i<MAX_N; ++i){
        inv[i] = pot(i, MOD-2);
        pot2[i] = 2*pot2[i-1]%MOD;
    }
}

int g(int x){
    return x * pot2[x]%MOD * inv[2] %MOD;
}

int f(int x){
    return (g(x) + x*(x-1)%MOD * pot2[x]%MOD * inv[4] %MOD) %MOD;
}

int odd(int x, int y){
    return pot2[x+y-1];
}

void solve(){
    int N, Q; cin >> N >> Q;
    string s; cin >>s;

    int x=0, y=0;
    for (char c : s){
        if (c == '0'){
            x++;
        } else {
            y++;
        }
    }

    while (Q--){
        int p; cin >> p;
        --p;

        if (s[p]=='0'){
            --x;
            ++y;
            s[p] = '1';
        } else {
            --y;
            ++x;
            s[p] = '0';
        }

        int res = 0;
        res = (res + f(x)*pot2[y]%MOD) %MOD;
        res = (res + f(y)*pot2[x]%MOD) %MOD;
        res = (res - g(x)*g(y)%MOD *2%MOD + MOD) %MOD;
        res = (res - odd(x,y) + MOD) %MOD;
        res = res*inv[4]%MOD;

        cout << res << '\n';
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    init();

    int T; cin >> T;
    while (T--) solve();
    return 0;
}
