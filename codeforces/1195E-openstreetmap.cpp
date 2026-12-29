#include <iostream>
#include <vector>
#include <deque>

using namespace std;

#define int long long

void solve(){
    int N, M, A, B; cin >> N >> M >> A >> B;
    int g,x,y,z; cin >> g >> x >> y >> z;

    vector<vector<int> > a(N, vector<int>(M));
    a[0][0] = g; 
    for (int i=0; i<N; ++i){
        a[i][0] = (i == 0 ? g : a[i-1][M-1]*x + y) % z;

        for (int j=1;j<M; ++j){
            a[i][j] = (a[i][j-1]*x + y) % z;
        }
    }

    vector<vector<int> > mnH(N, vector<int>(M, -1)); // tiras de longitud B horizontales dede (i,j) hasta (i, j+B-1)
    for (int i=0; i<N; ++i){
        deque<int> mins;
        for (int j=0; j<M; ++j){
            while (!mins.empty() && mins.back() > a[i][j]){
                mins.pop_back();
            }
            mins.push_back(a[i][j]);

            if (j-B >= 0 && mins.front() == a[i][j-B]) mins.pop_front();

            if (j-B+1 >= 0) mnH[i][j-B+1] = mins.front();
        }
    }

    int res=0;
    for (int j=0; j+B-1<M; ++j){
        deque<int> mins;

        for (int i=0; i<N; ++i){
            while (!mins.empty() && mins.back() > mnH[i][j]){
                mins.pop_back();
            }
            mins.push_back(mnH[i][j]);

            if (i-A >= 0 && mins.front() == mnH[i-A][j]) mins.pop_front();

            if (i-A+1 >= 0) res += mins.front();
        }
    }

    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}