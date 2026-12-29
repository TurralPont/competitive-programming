#include <iostream>
#include <vector>

using namespace std;

void solve(){
    int P; cin >> P;
    int N, D; cin >> N >> D;

    if (D == 1){ // no
        if (N==2){
            cout << "YES\n1 2\n";
        } else {
            cout << "NO\n";
        }
        return;
    }

    if (N < 2*D - 2){ // triple
        cout << "NO\n";
        return;
    }

    cout << "YES\n";

    if (N == 2*D - 2){
        for (int i=1; i<=D-1; ++i){
            cout << i << ' ' << i+1 << '\n';
        }
        for (int i=D-2; i>=1; --i){
            cout << i << ' ' << D+i << '\n';
        }
        return;
    }

    N -= 2*D-1;
    for (int i=1; i<=D-1; ++i){
        cout << i << ' ' << i+1 << '\n';
    }

    for (int i=1; i<=N; ++i){
        cout << 1 << ' ' << 2*D-1 + i << '\n';
    }

    for (int i=D-1; i>=1; --i){
        cout << i << ' ' << D+i << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}