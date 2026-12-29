#include <iostream>

using namespace std;

#define int long long

const int INF = 3e18;

void solve(){
    int Q; cin >> Q;

    int l=1, r=INF;
    while (Q--){
        int typ; cin >> typ;
        if (typ == 1){
            int a, b, n; cin >> a >> b >> n;

            int nl = (n==1 ? 1 : (a-b)*(n-1)+b+1), nr = (a-b)*n+b;
            
            if (nr < l || r < nl){
                cout << "0 ";
                continue;
            }

            l = max(l, nl);
            r = min(r, nr);

            cout << "1 ";
        } else if (typ == 2){
            int a, b; cin >> a >> b;

            int op1 = max((l-b-1)/(a-b)+1, 1LL);
            int op2 = max((r-b-1)/(a-b)+1, 1LL);

            if (op1 == op2){
                cout << op1 << ' ';
            } else {
                cout << "-1 ";
            }
        }
    }

    cout << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}