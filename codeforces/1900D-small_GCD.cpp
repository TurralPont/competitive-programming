#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MAX_A = 1e5+1;

void solve(){
    int N; cin >> N;

    vector<int> cnt(MAX_A+1, 0);
    for (int i=0; i<N; ++i){
        int x; cin >> x;
        cnt[x]++;
    }

    vector<int> prefCnt(MAX_A+1, 0);
    for (int i=1; i<=MAX_A; ++i){
        prefCnt[i] = cnt[i] + prefCnt[i-1];
    }

    vector<int> gcdT(MAX_A+1, 0);
    for (int i=1; i <= MAX_A; ++i){
        int prev=0;

        for (int j=i; j<=MAX_A; j+=i){ // two cases: 1) 3 mult. 2) 2 mult. + 1 skipper
            int rest = N - prefCnt[j];

            // 3 mult. is when our skipper is surprisingly a mult.
            gcdT[i] += cnt[j] * prev * rest; // one j, one prev and a third skipper
            gcdT[i] += (cnt[j] * (cnt[j] - 1) / 2) * (prev + rest); // two j and other
            gcdT[i] += (cnt[j] * (cnt[j] - 1) * (cnt[j] - 2) / 6); // three j
            prev += cnt[j];
        }
    }

    int res=0;
    for (int i=MAX_A; i > 0; --i){
        for (int j=2*i; j<=MAX_A; j+=i){
            gcdT[i] -= gcdT[j];
        }

        res += gcdT[i] * i;
    }

    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}