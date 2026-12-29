#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define int long long
#define pi pair<int,int>

void solve(){
    int N, X; cin >> N >> X;

    vector<vector<int> > a(N), b(N);
    vector<int> Ms(N);
    for (int i=0; i<N; ++i){
        int M; cin >> M;
        Ms[i] = M;

        for (int j=0; j<M; ++j){
            int x; cin >> x;
            b[i].push_back(x);
        }
        for (int j=0; j<M; ++j){
            int x; cin >> x;
            a[i].push_back(x);
        }
    }

    vector<int> currH(N, 0);
    priority_queue<pi, vector<pi>, greater<pi> > pq; // inversion 
    for (int i=0; i<N; ++i){
        int j=0;
        int nwInvst=0, nwProf=0;
        while (nwProf <= 0 && j < Ms[i]){
            nwProf -= b[i][j];
            nwInvst = max(nwInvst, -nwProf);
            nwProf += a[i][j];

            ++j;
        }

        if (nwProf > 0){
            pq.push({nwInvst, i});
        }
    }

    while (!pq.empty()){
        if (X < pq.top().first) break;

        int i=pq.top().second; pq.pop();
        int j=currH[i];

        int prof=0;
        while (prof <= 0 && j < Ms[i]){
            prof += a[i][j] - b[i][j];
            ++j;
        }
        currH[i] = j;
        X += prof;

        int nwInvst=0, nwProf=0;
        while (nwProf <= 0 && j < Ms[i]){
            nwProf -= b[i][j];
            nwInvst = max(nwInvst, -nwProf);
            nwProf += a[i][j];

            ++j;
        }

        if (nwProf > 0){
            pq.push({nwInvst, i});
        }
    }

    int mxH=0, resIx=0;
    for (int i=0; i<N; ++i){
        int auxX=X;
        int j = currH[i];
        while (j < Ms[i] && auxX >= b[i][j]){
            auxX += a[i][j] - b[i][j];
            ++j;
        }

        if (j > mxH){
            mxH = j;
            resIx = i;
        }
    }

    cout << mxH << ' ' << resIx+1 << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}