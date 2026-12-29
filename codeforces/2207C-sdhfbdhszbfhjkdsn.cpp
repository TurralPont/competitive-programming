#include <iostream>
#include <vector>
#include <stack>

using namespace std;

#define int long long
#define pi pair<int,int>

inline int log2_floor(int n){ return __builtin_clz(1) - __builtin_clz(n); }

struct sparse_table {
    int N, M;
    vector<vector<pi> > Table;

    sparse_table() : N(0), M(0) {}
    sparse_table(vector<int> vec) : N((int)vec.size()) {
        if (N == 0) {
            M = 0;
            return;
        }
        M = log2_floor(N);
        Table.assign(N, vector<pi>(M+1));

        for (int i = 0; i < N; ++i){
            Table[i][0] = pi(vec[i], i);
        }

        for (int j = 1; j <= M; ++j){
            for (int i = 0; i + (1 << j) <= N; ++i){
                Table[i][j] = max(Table[i][j-1], Table[i + (1 << (j-1))][j-1]);
            }
        }
    }

    int query(int a, int b){
        if (b < a) swap(a, b);
        int d = b - a + 1;
        int lg = log2_floor(d);
        pi left = Table[a][lg];
        pi right = Table[b - (1 << lg) + 1][lg];
        return max(left, right).second;
    }
};

void solve(){
    int N, H; cin >> N >> H;

    vector<int> a(N+2); a[0] = a[N+1] = H;
    for (int i=1; i<=N; ++i){
        cin >> a[i];
    }

    sparse_table Barriers(a);

    vector<int> water(N+2, 0);

    stack<int> st; st.push(0);
    for (int i=1; i<=N; ++i){
        int h = a[i];

        while (!st.empty() && a[st.top()] < h) st.pop();
        int j = st.top();
        st.push(i);

        water[i] += water[j] + (i - j) * (H - h);
    }

    while (!st.empty()) st.pop();
    st.push(N+1);

    vector<int> suffixWater(N+2, 0);
    for (int i=N; i>=1; --i){
        int h = a[i];

        while (!st.empty() && a[st.top()] < h) st.pop();
        int j = st.top();
        st.push(i);

        suffixWater[i] = suffixWater[j] + (j - i - 1) * (H - h) + (H - a[j]);
        water[i] += suffixWater[i];
    }

    int res = 0;
    for (int i = 1; i <= N; ++i) res = max(res, water[i]);

    for (int i=1; i<=N; ++i){
        for (int j=i+1; j<=N; ++j){
            int mid = Barriers.query(i, j);
            res = max(res, water[i] + water[j] - water[mid]);
        }
    }
    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}