#include <iostream>
#include <vector>
#include <map>

using namespace std;

#define int long long

void solve(){
    int N, K, L, R; cin >> N >> K >> L >> R;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    map<int,int> cnt1, cnt2;
    cnt1[a[0]]++;
    cnt2[a[0]]++;

    int res=0, act1=1, act2=1;
    int l=0, r1=0, r2=0; // [l,r]
    while(l <= r1 && r1 <= r2 && r2 < N){
        while(r1+1 < N && act1 < K){
            ++r1;

            int x = a[r1];
            cnt1[x]++;
            if (cnt1[x] == 1) ++act1;
        }

        while(r2+1 < N && act2 <= K){
            ++r2;

            int x = a[r2];
            cnt2[x]++;
            if (cnt2[x] == 1) ++act2;
        }

        int d2 = min(r2-l + (int)(act2 == K), R), d1 = max(r1-l+1, L);
        res += max(0LL, d2-d1+1);

        int y = a[l];
        cnt1[y]--;
        cnt2[y]--;
        if (cnt1[y] == 0)  {
            --act1;
        }
        if (cnt2[y] == 0){
            --act2;
        }

        ++l;
        if (r1 < l && l < N){
            r1 = l;
            int x = a[r1];
            cnt1[x]++;
            if (cnt1[x] == 1) ++act1;
        }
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