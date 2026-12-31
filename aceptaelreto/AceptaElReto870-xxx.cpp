#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <algorithm>

using namespace std;

#define int long long

int find(int i, vector<int> & par){
    return (par[i] == -1 ? i : par[i] = find(par[i], par));
}

void updPerson(int p, int S, int N, vector<int> & chairs, vector<int> & right, vector<int> & left, priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> & pq){
    int r = find(lower_bound(chairs.begin(), chairs.end(), p) - chairs.begin(), right);
    if (r == N) r = find(0, right);
    pq.push({(chairs[r] - p + S) % S, p, 0, r});

    int l = find(upper_bound(chairs.begin(), chairs.end(), p) - chairs.begin(), left);
    if (l == 0) l = find(N, left);
    --l;
    pq.push({(p - chairs[l] + S) % S, p, 1, l});
}

bool solve(){
    int S, N; cin >> S >> N;
    if (S==0) return false;

    vector<int> chairs(N), ppl(N+1);
    for (int & x : chairs) cin >> x;
    for (int & x : ppl) cin >> x;

    map<int, int> cnt;
    for (int x : ppl) ++cnt[x];

    vector<int> right(N+1, -1), left(N+1, -1);

    priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;
    for (auto & par : cnt) updPerson(par.first, S, N, chairs, right, left, pq);
    // pq -> dist, sector, direction, chair idx

    int ix=0;
    while (ix<N){
        vector<int> person = pq.top(); pq.pop();
        int p = person[1], c = person[3];
        if (right[c] != -1 || cnt.count(p) == 0) continue;

        right[c] = c+1;
        left[c+1] = c;
        cnt[p]--;
        if (cnt[p] == 0) cnt.erase(p);
        
        ++ix;
        if (ix == N) break;

        auto it = cnt.lower_bound(chairs[c]);
        if (it == cnt.end()) it = cnt.begin();
        updPerson(it->first, S, N, chairs, right, left, pq);

        it = cnt.upper_bound(chairs[c]);
        if (it == cnt.begin()) it = cnt.end();
        --it;

        updPerson(it->first, S, N, chairs, right, left, pq);
    }

    cout << cnt.begin()->first << '\n';
    return true;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while(solve());
    return 0;
}