#include <iostream>

using namespace std;

#define int long long

int ask(int x){
    cout << "Q " << x << endl;

    int r; cin >> r;
    if (r == -1) exit(0);
    return r;
}

int inser(int x){
    cout << "I " << x << endl;

    int r; cin >> r;
    if (r == -1) exit(0);
    return r;
}

void ans(int k, int c){
    cout << "A " << k << ' ' << c << endl;
}

void solve(){
    int N; cin >> N;
    int pt = (1LL <<N);

    cout << 0 << endl;

    int k=-1;
    if (inser(0) == 1){
        k = 1;
        inser(pt-1);
    } 

    int l=1, r=pt; // esta en [l, r)
    while (l+1 < r){
        int m = (r+l)/2;

        if (ask(m) == 1){
            l = m;
        } else {
            r = m;
        }
    }

    int c = l;
    if (k == -1){
        if (c == pt-1){
            int S = inser(1); // OR -> pt-1, XOR -> pt-1-1
            if (S == 2){
                k = 2;
            } else {
                k = 3;
            }

        } else {
            inser(pt-1); // OR -> pt-1, XOR -> not c

            if (ask(pt-1)){
                k = 2;
            } else {
                k = 3;
            }
        }
    }

    ans(k, c);
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}