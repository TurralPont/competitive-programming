#include <iostream>
#include <vector>
#include <algorithm> 

using namespace std;

#define pi pair<int,int>

const int INF = 1e9;

int log2_ceil(int n){
    return 31  - __builtin_clz(n) + (__builtin_popcount(n) != 1);
}

inline int L(int node){
    return node * 2;
}
inline int R(int node){
    return node * 2 + 1;
}

struct segment_tree {
    int N, numElements;
    vector<int> st, lazy;

    segment_tree(vector<int> a) : numElements(a.size()) {
        N = (1 << log2_ceil(numElements));

        st.assign(2*N, -INF);
        lazy.assign(2*N, 0);

        for (int i=0; i<numElements; ++i) st[i+N] = a[i];
        for (int i=N-1; i>=1; --i) st[i] = max(st[L(i)], st[R(i)]);
    }

    void push_down(int node){
        if (node < N){
            lazy[L(node)] += lazy[node];  
            lazy[R(node)] += lazy[node];
        }

        st[node] += lazy[node];
        lazy[node] = 0;
    }

    void update(int node, int l, int r, int a, int b, int val){
        push_down(node);

        if (b < l || r < a) return;

        if (a <= l && r <= b) {
            lazy[node] += val;
            push_down(node);
            return;
        }

        int m = (l+r)/2;
        update(L(node), l, m, a, b, val);
        update(R(node), m+1, r, a, b, val);

        st[node] = max(st[L(node)], st[R(node)]);
    }

    void update(int a, int b, int val){
        update(1, 0, N-1, a, b, val);
    }

    int query(int node, int l, int r, int a, int b){
        if (b < l || r < a) return -INF;

        if (lazy[node] != 0) push_down(node);

        if (a <= l && r <= b){
            return st[node];
        }

        int m = (l+r)/2;
        int res = -INF;
        if (a <= m){
            res = max(res, query(L(node), l, m, a, b));
        }
        if (b >= m+1){
            res = max(res, query(R(node), m+1, r, a, b));
        }

        return res;
    }

    int query(int a, int b){
        return query(1, 0, N-1, a, b);
    }

    int query(){
        return query(1, 0, N-1, 0, numElements-1);
    }
};

void solve(){
    int N, M; cin >> N >> M;

    vector<int> a(N); 
    for (int & x : a) cin >> x;

    vector<vector<int>> open(N), close(N);
    vector<pi> segs(M);
    for (int i=0; i<M; ++i){
        int l, r; cin >> l >> r;
        --l; --r;

        segs[i] = pi(l,r);
        open[l].push_back(r);
        close[r].push_back(l);
    }


    segment_tree Array(a);
    int ix, res=0;
    for (int i=0; i<N; ++i){
        for (int r : open[i]){
            Array.update(i, r, -1);
        }

        int top = Array.query(), bot = Array.query(i, i);
        int d = top-bot;

        if (d > res){
            ix = i;
            res = d;
        }

        for (int l : close[i]){
            Array.update(l, i, +1);
        }
    }

    vector<int> resSegs;
    for (int i=0; i<M; ++i){
        auto [l,r] = segs[i];

        if (l <= ix && ix <= r){
            resSegs.push_back(i+1);
        }
    }

    cout << res << '\n';
    cout << resSegs.size() << '\n';
    for (int s : resSegs) cout << s << ' ';
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}