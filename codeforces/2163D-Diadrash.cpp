#include <iostream>
#include <vector>

using namespace std;

int ask(int l, int r){
    cout << "? " << l+1 << ' ' << r+1 << endl;

    int x; cin >> x;
    return x;
}

void solve(){
    int N, Q; cin >> N >> Q;

    vector<int> mxR(N, -1);
    for (int i=0; i<Q; ++i){
        int l, r; cin >> l >> r;
        --l; --r;

        mxR[l] = max(mxR[l], r);
    }

    int mx=-1;
    for (int i=0; i<N; ++i){
        if (mxR[i] == -1) continue;

        int r = mxR[i];
        if (r <= mx) { // is contained
            mxR[i] = -1;
        } else {
            mx = r;
        }
    }

    int mid = (N-1)/2; // 0 1 2 3 4
    int half = ask(0, mid);

    int res=0;
    for (int i=0; i<N; ++i){
        if (mxR[i] == -1) continue;
        int l=i, r = mxR[i];

        if (half == 0 && r <= mid) {
            continue;
        } else if (half != 0 && l > mid){
            break;
        }

        res = max(res, ask(l, r));
    }

    cout << "! " << res << endl;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}