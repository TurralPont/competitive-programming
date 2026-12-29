#include <iostream>
#include <vector>

using namespace std;

#define int long long

void f(int ix, int a, int c, vector<int> & arr, vector<vector<int> > & res){
    int b = 1+2+3-a-c;

    if (ix < 0) return;

    int x = arr[ix];
    f(ix-1-x, a, b, arr, res);
    res.push_back({ix, a, c});
    
    if (x == 0){
        f(ix-1, b, c, arr, res);
    } else {
        f(ix-1-x, b, a, arr, res);
        f(ix-1, a, c, arr, res);
    }
}

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    for (int i=0; i<N; ++i){
        if (a[i] > i) {
            cout << "NO\n";
            return;
        }
    }
    cout << "YES\n";

    vector<vector<int> > res;
    f(N-1, 1, 3, a, res);

    cout << res.size() << '\n';
    for (vector<int> v : res){
        cout << v[0]+1 << ' ' << v[1] << ' ' << v[2] << '\n';
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}