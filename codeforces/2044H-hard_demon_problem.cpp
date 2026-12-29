#include <iostream>
#include <vector>

using namespace std;

#define int long long

struct RSQ {
    int N;
    vector<vector<vector<int> > > sum;

    RSQ(vector<vector<int> > & a) : N((int)a.size()), sum(N, vector<vector<int> >(N, vector<int>(3))) {
        sum[0][0][0] = a[0][0];
        sum[0][0][1] = sum[0][0][2] = 0;
        for (int i=1; i<N; ++i){
            sum[i][0][0] = sum[i-1][0][0] + a[i][0];
            sum[0][i][0] = sum[0][i-1][0] + a[0][i];

            sum[i][0][1] = sum[i-1][0][1] + a[i][0] * i;
            sum[0][i][2] = sum[0][i-1][2] + a[0][i] * i;
        }

        for (int i=1; i<N; ++i){
            for (int j=1; j<N; ++j){
                sum[i][j][0] = sum[i][j-1][0] + sum[i-1][j][0] - sum[i-1][j-1][0] + a[i][j];
                sum[i][j][1] = sum[i][j-1][1] + sum[i-1][j][1] - sum[i-1][j-1][1] + a[i][j] * i;
                sum[i][j][2] = sum[i][j-1][2] + sum[i-1][j][2] - sum[i-1][j-1][2] + a[i][j] * j;
            }
        }
    }

    int query(int x1, int y1, int x2, int y2, int mod){
        int res = sum[x2][y2][mod];

        if (x1 > 0){
            res -= sum[x1-1][y2][mod];
        }
        if (y1 > 0){
            res -= sum[x2][y1-1][mod];
        }
        if (x1 > 0 && y1 > 0){
            res += sum[x1-1][y1-1][mod];
        }

        return res;
    }
};

void solve(){
    int N, Q; cin >> N >> Q;

    vector<vector<int> > a(N, vector<int>(N));
    for (vector<int> & vec : a){
        for (int & x : vec){
            cin >> x;
        }
    }

    // sum_(i,j) a_{i,j} * ((y2-y1+1)*(i-x1) + (j-y1+1)) -> 0 indexed
    // = (y2-y1+1)*sum(a_{i,j} * i) + sum(a_{i,j} * j) + (y1x1 - y2x1 -x1 -y1 + 1) * sum(a_{i,j})

    RSQ Matrix(a);

    while (Q--){
        int x1,y1,x2,y2; cin >> x1 >> y1 >> x2 >> y2;
        --x1; --y1; --x2; --y2;

        int res=0;

        res += (y2-y1+1)*Matrix.query(x1,y1,x2,y2, 1);
        res += Matrix.query(x1,y1,x2,y2, 2);
        res += (y1*x1 - y2*x1 - x1 - y1 + 1) * Matrix.query(x1,y1,x2,y2, 0);

        cout << res << ' ';
    }
    cout << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}