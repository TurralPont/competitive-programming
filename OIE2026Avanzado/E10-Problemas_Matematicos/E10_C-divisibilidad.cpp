#include <iostream>

using namespace std;

void solve(){
    int a, b; cin >> a >> b;
    if (b > a) swap(a,b);
    
    if (a % 2 == b%2 && b%2 == 1){
        cout << a - b << '\n';
    } else {
        cout << a + b << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    
    int T; cin >> T;
    while (T--) solve();
    return 0;
}