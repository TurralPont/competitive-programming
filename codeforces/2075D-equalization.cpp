#include <iostream>
#include <vector>
#include <map>

using namespace std;

#define int long long

const int INF = 9e18;
const int LOG_MAX = 61; // ~log2(10^17)
int minCost[LOG_MAX][LOG_MAX];

void init(){
    for (int i=0; i<LOG_MAX; ++i){
        for (int j=0; j<LOG_MAX; ++j){
            minCost[i][j] = INF;
        }
    }
    minCost[0][0] = 0;

    for (int k=1; k<LOG_MAX; ++k){
        for (int i=LOG_MAX-1; i>=0; --i){
            for (int j=LOG_MAX-1; j>=0; --j){
                if (i-k >= 0){
                    minCost[i][j] = min(minCost[i][j], minCost[i-k][j] + (1LL<<k));
                }
                if (j-k >= 0){
                    minCost[i][j] = min(minCost[i][j], minCost[i][j-k] + (1LL<<k));
                }
            }
        }
    }
}

int log2_floor(int num){
    return __builtin_clzll(1LL) - __builtin_clzll(num);
}

int valid(int x, int y, int a, int b){
    return (x >> a) == (y >> b);
}

void solve(){
    int x, y; cin >> x >> y;

    if (x < y){
        swap(x,y);
    }

    if (x == 0){
        cout << "0\n";
        return;
    } else if (y == 0){
        int lg = log2_floor(x);
        cout << minCost[0][lg+1] << '\n';
        return;
    }

    int i=log2_floor(x)+1, j=log2_floor(y)+1;
    while (i>=0 && j>=0){
        bool btX = (x & (1LL<<i)), btY = (y & (1LL<<j));
        if (btX != btY) break;

        --i; --j;
    }
    ++i; ++j;

    if ((i==1 && j==1) || (i==2 && j==2)){ // hate base cases
        for (int ni=1; ni<=3; ++ni){
            for (int nj=1; nj<=3; ++nj){
                if (valid(x,y,ni,nj) && (minCost[i][j] > minCost[ni][nj])){
                    i=ni;
                    j=nj;
                }
            }
        }
    }

    int res=INF;
    while (true){
        res = min(res, minCost[i][j]);
        if ((x>>i) == 0) break;
        ++i; ++j;
    }

    cout << res << '\n';
} // after reading editorial I realized I could've done just O(log^3(n) + Q*log^2(n)) and pack it up :(

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    init();

    int T; cin >> T;
    while (T--) solve();
    return 0;
}