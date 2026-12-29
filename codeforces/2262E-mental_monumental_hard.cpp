#include <iostream>
#include <vector>

using namespace std;

const int INF = 1e9+1;

int log2_floor(int num){
    return __builtin_clz(1) - __builtin_clz(num);
}
int log2_ceil(int num){
    return log2_floor(num) + (__builtin_popcount(num) != 1);
}

inline int L(int i){
    return 2*i;
}

inline int R(int i){
    return 2*i+1;
}

struct segment_tree {
    int numElements, N;
    vector<int> seg, lazy;

    segment_tree(int sz) : numElements(sz) {
        N = (1 << log2_ceil(numElements));

        seg.assign(2*N, 0);
        lazy.assign(2*N, 0);
    }

    void addLazy(int node, int lz){
        if (node >= 2*N) return;
        lazy[node] += lz;
    }

    void pushDown(int node){
        addLazy(L(node), lazy[node]);
        addLazy(R(node), lazy[node]);

        seg[node] += lazy[node];
        lazy[node] = 0;
    }

    int get(int node, int l, int r, int a, int b){
        if (b < l || r < a) return INF;

        pushDown(node);

        if (a <= l && r <= b){
            return seg[node];
        }

        int m = (r+l)/2;
        return min(get(L(node), l, m, a, b), get(R(node), m+1, r, a, b));
    }

    int get(int l, int r){
        return get(1, 0, N-1, l, r);
    }

    void update(int node, int l, int r, int a, int b, int val){
        pushDown(node);
        if (b < l || r < a) return;

        if (a <= l && r <= b){
            addLazy(node, val);
            pushDown(node);
            return;
        }

        int m = (r+l)/2;
        update(L(node), l, m, a, b, val);
        update(R(node), m+1, r, a, b, val);
        seg[node] = min(seg[L(node)], seg[R(node)]);
    }

    void update(int l, int r, int val){
        update(1, 0, N-1, l, r, val);
    }

    void place(int x){ // x becomes working class
        update(0, x-1, +1); // no need 4 food
        update(x, x, +INF); // we dont have to worry abt x
    }

    void addRich(int x){
        update(0, (x+1)/2 - 1, +1); // add one possible donnor
    }

    void addPoor(int x){
        update(0, x, -1); // one more mouth to feed
    }

    void makeWork(int x){
        update(0, (x+1)/2 - 1, -1); // x gives up as donnor
        place(x); // x goes from rich to working class
    }
};

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    segment_tree ST(2*N+2);
    vector<bool> cnt(2*N+2, false);
    int res=0; ST.addPoor(0);
    for (int i=0; i<N; ++i){
        int x=min(2*N+1, a[i]);

        if (cnt[x] == false && x <= res){
            ST.place(x);
        } else {
            ST.addRich(x);
        }
        cnt[x] = true;

        while (ST.get(0, res) >= 0){
            ++res;
            ST.addPoor(res);
            if (cnt[res]){
                ST.makeWork(res);
            }
        }

        cout << res << ' ';
    }
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}