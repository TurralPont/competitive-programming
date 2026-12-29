#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long
#define pi pair<int,int>

void solve(){
    int N, K; cin >> N >> K;

    vector<pi> a(N);
    for (int i=0; i<N; ++i){
        int x; cin >> x;  
        a[i] = pi(x,i);
    }
    sort(a.begin(), a.end());

    int r=N-1;
    for (int l=0; l<r; ++l){
        while(l < r-1 && a[l].first + a[r].first > K){
            --r;
        }

        if (a[l].first + a[r].first == K){
            int ix1 = a[l].second+1, ix2 = a[r].second+1;
            if (ix1 > ix2) swap(ix1, ix2);

            cout << ix1 << ' ' << ix2 << '\n';
            return;
        }
    }

    cout << "IMPOSSIBLE\n";
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}