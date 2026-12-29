#include <iostream>
#include <map>

using namespace std;

void solve(){
    int N; cin >> N;

    map<int,bool> cols, diags; // parity. false -> even
    for (int i=0; i<N; ++i){
        int x,y; cin >> x >> y;

        cols[x] ^= 1;
        diags[x+y] ^= 1;
    }

    int s=0;
    for (auto [c, p] : cols){
        if (p){
            s = c;
            break;
        }
    }

    int d;
    for (auto [c, p] : diags){
        if (p){
            d = c;
            break;
        }
    }

    // s+t = d <==> t = d-s
    int t = d-s;

    cout << s << ' ' << t << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}