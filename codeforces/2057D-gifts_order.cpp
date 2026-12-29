#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 1e9+1;
const int mp[2] = {-1, +1};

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

struct node {
    int res;
    int inf[2][2]; // i->left/rigth; j->min/max

    node() {
        res = -INF;
        inf[0][0] = inf[0][1] = inf[1][0] = inf[1][1] = -INF;
    }

    node(int x, int p) {
        res = 0;
        for (int i=0;i<2;++i){
            for(int j=0;j<2; ++j){
                inf[i][j] = -p*mp[i] + x*mp[j];
            }
        }
    }
};

const node NaN;

node operator*(node a, node b){
    node c;

    c.res = max(a.res, b.res);
    for (int j=0; j<2; ++j){
        c.res = max(c.res, a.inf[0][j] + b.inf[1][j^1]);
    }
    
    for (int i=0;i<2;++i){
        for (int j=0;j<2;++j){
            c.inf[i][j] = max(a.inf[i][j], b.inf[i][j]);
        }
    }

    return c;
}

struct segment_tree {
    int numElements, N;
    vector<node> seg;

    segment_tree(vector<int> & a) : numElements(a.size()) {
        N = (1 << log2_ceil(numElements));

        seg.assign(2*N, NaN);
        for (int i=0; i<numElements; ++i){
            seg[N+i] = node(a[i], i);
        }

        for (int i=N-1; i>=1; --i){
            seg[i] = seg[L(i)]*seg[R(i)];
        }
    }

    int get(){
        return seg[1].res;
    }

    void update(int pos, int val){
        seg[N+pos] = node(val,pos);
        int i = pos+N;
        while (i > 1){
            i /= 2;
            seg[i] = seg[L(i)]*seg[R(i)];
        }
    }
};

void solve(){
    int N, Q; cin >> N >> Q;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    segment_tree ST(a);
    cout << ST.get() << '\n';

    while (Q--){
        int p, x; cin >> p >> x;
        ST.update(p-1, x);

        cout << ST.get() << '\n';
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}