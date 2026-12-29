#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<int> newCode(N+1, -1);
    int K=1;
    for (int i=0; i<N; ++i){
        int x = a[i];
        if (newCode[x] == -1){
            newCode[x] = K++;
        } 
        cout << newCode[x] << ' ';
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