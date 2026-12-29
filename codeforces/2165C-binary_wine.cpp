#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

const int BITS = 30;

void solve(){
    int N, Q; cin >> N >> Q;

    vector<int> a(N);
    for (int & x : a) cin >> x;
    sort(a.rbegin(), a.rend());

    while (Q--){
        int c; cin >> c;

        priority_queue<int> pq;
        for (int i=0; i<min(BITS, N); ++i){
            pq.push(a[i]);
        }

        int res=0;
        for (int j=BITS-1; j>=0; --j){
            int msk = c & (1LL << j);
            if (msk == 0) continue;

            int tp = pq.top(); pq.pop();

            if (msk > tp){
                res += msk-tp;
                pq.push(0);
            } else {
                pq.push(tp-msk);
            }
        }

        cout << res << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}