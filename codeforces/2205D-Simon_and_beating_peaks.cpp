#include <iostream>
#include <vector>

using namespace std;

#define pi pair<int,int>

const int INF = 1e9;

inline int log2_floor(int num){
    return __builtin_clz(1) - __builtin_clz(num);
}

struct sparse_table {
    int N, M;
    vector<vector<pi> > Table;

    sparse_table(int sz, vector<int> & a){
        N = sz;
        M = log2_floor(N);
        Table.assign(N, vector<pi>(M+1));

        for (int i=0; i<N; ++i){
            Table[i][0] = pi(a[i],i);
        }

        for (int j=1; j<=M; ++j){
            for (int i=0; i+(1<<(j-1)) < N; ++i){
                Table[i][j] = max(Table[i][j-1], Table[i + (1<<(j-1))][j-1]);
            }
        }
    }

    int get(int l, int r){
        int d = r-l+1;
        int lg = log2_floor(d);

        return max(Table[l][lg], Table[r-(1<<lg) + 1][lg]).second;
    }
};

int getMin(int l, int r, vector<int> & a, sparse_table & Table){
    if (l == r) return 0;
    if (r < l) return INF;

    int ix = Table.get(l, r);

    int left = getMin(l, ix-1, a, Table) + r-ix; // we kill one side and the other we go on and try to clutch
    int right = getMin(ix+1, r, a, Table) + ix-l;

    return min(left, right);
}

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    sparse_table Table(N, a);
    cout << getMin(0, N-1, a, Table) << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}