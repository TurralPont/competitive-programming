#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

const int INF = 3e18;

// merge sort mogs quick sort

void solve(){
    int N, Q; cin >> N >> Q;

    vector<int> a(N);
    for (int & x : a) cin >> x;
    sort(a.rbegin(), a.rend());

    while (Q--){
        int m, c; cin >> m >> c;

        vector<int> b;
        int r=c;
        for (int l=0; l<c; ++l){
            int x = a[l]-m;

            while (r < N && a[r] > x){
                b.push_back(a[r]);
                ++r;
            }
            b.push_back(x);
        }
        while (r < N){
            b.push_back(a[r]);
            ++r;
        }
        
        swap(a, b);
    }

    for (int n : a) cout << n << ' ';
    cout << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}
