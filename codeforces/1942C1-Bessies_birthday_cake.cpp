#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve(){
    int N, X, Y; cin >> N >> X >> Y;

    vector<int> a(X);
    for (int & x : a) cin >> x;
    sort(a.begin(), a.end());
    a.push_back(N + a[0]); 

    int res = X - 2;
    for (int i=0; i<X; ++i){
        if (a[i+1] - a[i] - 1 == 1){
            ++res;
        }
    }

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}