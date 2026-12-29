#include <iostream>

using namespace std;

void solve(){
    int N; cin >> N;
    cout << 100 - N << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}