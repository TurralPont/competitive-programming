#include <iostream>
#include <vector>

using namespace std;

#define int long long
#define pi pair<int,int>

const int MAX = 9;
const int pt = (1<<9);
const int INF = 1e18;

int readMask(){
    int x=0;
    int f; cin >> f;
    for (int i=0; i<f; ++i){
        int b; cin >> b; --b;
        x |= (1 << b);
    }
    return x;
}

void solve(){
    int N, M; cin >> N >> M;

    vector<int> cntPeople(pt, 0);
    for (int i=0; i<N; ++i){
        int x = readMask();
        cntPeople[x]++;
    }

    vector<int> price(M+1); price[M] = INF;
    vector<pi> pizzaId(pt, pi(M, M));
    for (int i=0; i<M; ++i){
        int c; cin >> c;
        price[i] = c;
        int x = readMask();

        int f = pizzaId[x].first, s = pizzaId[x].second;
        if (c <= price[f]){
            s = f;
            f = i;
        } else if (c < price[s]){
            s = i;
        }

        pizzaId[x] = pi(f, s);
    }

    vector<int> F = cntPeople;
    for (int i=0; i<MAX; ++i){
        for (int x=0; x<pt; ++x){
            if (x & (1<<i)){
                F[x] += F[x ^ (1 << i)];
            }
        }
    }

    int res=0, mn=INF;
    int x,y;
    for (int i=0; i<pt; ++i){
        int f = pizzaId[i].first;

        if (f == M) continue;

        for (int j=i; j<pt; ++j){
            int s = (j == i ? pizzaId[j].second : pizzaId[j].first);

            if (s == M) continue;

            int msk = i | j;

            if (F[msk] > res || (F[msk] == res && mn > price[f]+price[s])){
                res = F[msk];
                mn = price[f]+price[s];
                x = f+1;
                y = s+1;
            }
        }
    }

    cout << x << ' ' << y << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}