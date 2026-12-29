#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <math.h>

using namespace std;

#define int long long

const int MAX = 1e6+1;

struct Query {
    int l, r, ix, S;

    Query() {}
    Query(int _l, int _r, int _ix, int _S) : l(_l), r(_r), ix(_ix), S(_S) {}
};

bool operator<(const Query &a, const Query &b){
    return a.l / a.S < b.l / b.S || (a.l / a.S == b.l / b.S && a.r < b.r);
}

void add(int num, vector<int> & cnt, int & sum){
    sum += num * (1 + 2*cnt[num]++); // sum += (cnt+1)^2*num - cnt^2*num = num * (2*cnt + 1)
}
void subtract(int num, vector<int> & cnt, int & sum){
    sum += num * (1 - 2*cnt[num]--); // sum += (cnt-1)^2*num - cnt^2*num = num * (1 - 2*cnt)
}

void solve(){
    int N, Q; cin >> N >> Q;

    vector<int> arr(N);
    for (int & x : arr) cin >> x;

    int S = sqrt(N); // bucket/block size

    vector<Query> queries;
    for (int i=0; i<Q; ++i){
        int l, r; cin >> l >> r;
        --l; --r;

        queries.push_back(Query(l, r, i, S));
    }
    sort(queries.begin(), queries.end());

    vector<int> resQuery(Q);

    vector<int> cnt(MAX+1, 0);
    int l = 0, r = -1; 
    int sum = 0;

    for (Query q : queries){
        int ql = q.l, qr = q.r;
        
        while (l < ql) subtract(arr[l++], cnt, sum);
        while (l > ql) add(arr[--l], cnt, sum);
        while (r < qr) add(arr[++r], cnt, sum);
        while (r > qr) subtract(arr[r--], cnt, sum);

        resQuery[q.ix] = sum;
    }

    for (int n : resQuery){
        cout << n << '\n';
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}