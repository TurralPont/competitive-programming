#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MAX_A = 1e6;

int cnt[MAX_A+1];

void solve(){
    int N; cin >> N;

    vector<int> a;
    for (int i=0; i<N; ++i){
        int x; cin >> x;
        if (cnt[x] == 0) a.push_back(x);
        cnt[x]++;
    }

    N = a.size();

    int res=0;
    for (int i=0; i<=N; ++i){
        int ai = a[i];
        int cntAi = cnt[ai];

        if (cntAi >= 3) res += cntAi*(cntAi-1)*(cntAi-2); // * 3! / 3!

        for (int b=2; b*b*i <= MAX_A; ++b){
            int cntAj = cnt[ai * b], cntAk = cnt[ai * b * b];

            res += cntAi * cntAj * cntAk;
        }
    }

    cout << res << '\n';

    for (int i=0; i<N; ++i){
        cnt[a[i]] = 0;
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}