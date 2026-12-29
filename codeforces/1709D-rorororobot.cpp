#include <iostream>
#include <vector>

using namespace std;

#define int long long

int log2_floor(int n){
    return __builtin_clzll(1) - __builtin_clzll(n);
}

struct sparse_table {
    int N, M;
    vector<vector<int> > Table;

    sparse_table(vector<int> & a) {
        N = a.size();
        M = log2_floor(N);

        Table.assign(M+1, vector<int>(N));
        for (int i=0; i<N; ++i){
            Table[0][i] = a[i];
        }

        for (int j=1; j<=M; ++j){
            for (int i=0; i+(1<<j)-1 < N; ++i){
                Table[j][i] = max(Table[j-1][i], Table[j-1][i + (1 << (j-1))]);
            }
        }
    }

    int query(int l, int r){
        if (l > r) swap(l, r);

        int d = r-l+1;
        int lg = log2_floor(d);

        return max(Table[lg][l], Table[lg][r - (1 << lg) + 1]);
    }
};


void solve(){
    int N, M; cin >> N >> M;

    vector<int> a(M);
    for (int & x : a) cin >> x;

    sparse_table Heights(a);

    int Q; cin >> Q;
    while (Q--){
        int x0, y0, x1, y1, k; cin >> y0 >> x0 >> y1 >> x1 >> k;
        --x0; --x1;

        int dx = abs(x0-x1), dy = abs(y0-y1);
        if (dx % k != 0 || dy % k != 0){
            cout << "NO\n";
            continue;
        }

        int top = y0 + (N-y0)/k * k; // y0 + ck = N <==> c = (N-y0)/k
        int barrier = Heights.query(x0, x1);

        cout << (top > barrier ? "YES\n" : "NO\n");
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}