#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long
#define pi pair<int,int>

// id rather do this than waste ttime thinking another way

const int INF = 3e18;

int log2_ceil(int n){
  return 63  - __builtin_clzll(n) + (__builtin_popcountll(n) != 1);
}

inline int L(int node){
  return node * 2;
}
inline int R(int node){
  return node * 2 + 1;
}

struct segment_tree {
    int numElements, N;
    vector<pi> seg;

    segment_tree(vector<int> a) : numElements(a.size()) {
        N = (1 << log2_ceil(numElements));

        seg.assign(2*N, pi(-INF,-1));
        for (int i=0; i<numElements; ++i) seg[N+i] = pi(a[i],i);

        for (int i = N-1; i>=1; --i) seg[i] = max(seg[L(i)], seg[R(i)]);
    }

    void update(int pos, int val){
        pos = pos+N;

        seg[pos] = pi(val, pos-N);
        pos /= 2;

        for (int i=pos; i>=1; i/=2){
            seg[i] = max(seg[L(i)], seg[R(i)]);
        }
    }

    int query(){
        return seg[1].second;
    }
};

void solve(){
    int D, C, N; cin >> D >> C >> N;

    vector<int> a(C);
    for (int & x : a) cin >> x;

    segment_tree Audiences(a);
    vector<int> minutes(C, 0);
    int prev=0;
    for (int i=0; i<N; ++i){
        int m, u; cin >> m >> u;

        int mx = Audiences.query();
        minutes[mx] += m - prev;

        for (int j=0; j<u; ++j){
            int c, e; cin >> c >> e; --c;
            Audiences.update(c, e);
        }
        prev = m;
    }

    int mx = Audiences.query();
    minutes[mx] += D - prev;

    vector<pi> res;
    for (int i=0; i<C; ++i){
        if (minutes[i] > 0){
            res.push_back(pi(-minutes[i], i+1));
        }
    }
    sort(res.begin(), res.end());

    for (pi par : res){
        cout << par.second << ' ' << -par.first << '\n';
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}