#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
    int N; cin >> N;

    vector<int> grad(N, 0);
    for (int i=0; i<N-1; ++i){
        int u, v; cin >> u >> v;

        grad[u]++;
        grad[v]++;
    }

    int cnt3=0;
    for (int g : grad){
        if (g >= 2) cnt3 += g*(g-1)/2; // g choose 2
    }

    int CN3 = N * (N-1) * (N-2) / 6; // n choose 3
    int cnt2 = (N-1) * (N-2); // aristas * nodos restantes

    cout << CN3 - cnt2 + cnt3 << '\n'; // Principio Inclusión-Exclusión
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}