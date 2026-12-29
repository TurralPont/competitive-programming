#include <iostream>
#include <vector>
#include <map>

using namespace std;

#define int long long

int log2_ceil(int num){
    return __builtin_clzll(1) - __builtin_clzll(num) + (__builtin_popcountll(num) != 1);
}

inline int L(int n){
    return 2*n;
}

inline int R(int n){
    return 2*n+1;
}

struct segment_tree {
    int N, numElements;
    vector<int> st, lazy;

    segment_tree(int sz) : numElements(sz) {
        N = (1 << log2_ceil(numElements));

        st.assign(2*N, 0);   // elementos impares
        lazy.assign(2*N, 0); // cambiar paridad (se suma uno ==> cambia paridad)
    }

    void pushDown(int node, int l, int r){
        if (lazy[node] == 0) {
            return;
        }
        st[node] = (r-l+1) - st[node]; 
        lazy[node] = 0;

        if (l != r){
            lazy[L(node)] ^= 1; // cambiamos paridad
            lazy[R(node)] ^= 1;
        }

    }

    void addLazy(int node){
        lazy[node] ^= 1;
    }

    void update(int node, int l, int r, int a, int b){ // cambiar paridad
        pushDown(node, l, r);

        if (b < l || r < a) return;

        if (a <= l && r <= b){
            addLazy(node);
            pushDown(node, l, r);
            return;
        }

        int m = (l+r)/2;
        update(L(node), l, m, a, b);
        update(R(node), m+1, r, a, b);

        st[node] = st[L(node)] + st[R(node)];
    }

    void update(int l, int r){
        if (l > r) return;
        update(1, 0, N-1, l, r);
    }

    int query(int node, int l, int r, int a, int b){
        if (b < l || r < a) return 0;
        pushDown(node, l, r);

        if (a <= l && r <= b){
            return st[node];
        }

        int m = (l+r)/2;
        return query(L(node), l, m, a, b) + query(R(node), m+1, r, a, b);
    }

    int query(int l, int r){
        return query(1, 0, N-1, l, r);
    }
};

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    segment_tree ST(N);

    map<int,int> lastPos;
    int res=0;
    for (int i=0; i<N; ++i){
        int x = a[i];
        int x0 = (lastPos.count(x) ? lastPos[x] : -1);

        ST.update(x0+1, i);
        lastPos[x] = i;

        res += ST.query(0, N-1);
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