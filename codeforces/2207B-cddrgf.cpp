#include <iostream>
#include <vector>
#include <set>

using namespace std;

void prnt(multiset<int> st){
    for (int n : st){
        cout << n << ' ';
    }
    cout << '\n';
}

void solve(){
    int N, M, L; cin >> N >> M >> L;

    M = min(M, N+1);
    multiset<int> ds;
    for (int i=0; i<M; ++i){
        ds.insert(0);
    }

    vector<int> a(N);
    for (int & x : a) cin >> x;

    int j = 0;
    for (int i = 1; i <= L; ++i){
        int val = *ds.begin();
        ds.extract(val);
        ds.insert(val + 1);

        if (j < N && a[j] == i){
            int val2 = *prev(ds.end());
            ds.extract(val2);

            if (M <= N - j){
                ds.insert(0);
            } else {
                --M;
            }
            ++j;
        }
    }

    if (!ds.empty()) cout << *prev(ds.end()) << '\n';
    else cout << 0 << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}