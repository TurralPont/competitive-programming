#include <iostream>
#include <vector>

using namespace std;

#define int long long
#define pi pair<int,int>

// i read the first hint

int log2_floor(int num){
   return __builtin_clz(1) - __builtin_clz(num);
}

struct sparse_table {
   int N, M;
   vector<vector<int> > Table;

   sparse_table(vector<int> a) {
       N = a.size();
       M = log2_floor(N);

       Table.assign(M+1, vector<int>(N));
       for (int i=0; i<N; ++i) Table[0][i] = a[i];

       for (int j=1; j<=M; ++j){
           for (int i=0; i+(1 << (j-1)) < N; ++i){
               Table[j][i] = min(Table[j-1][i], Table[j-1][i + (1 << (j-1))]);
           }
       }
   }

   int get(int l, int r){
       int d = r-l+1;
       int lgD = log2_floor(d);

       return min(Table[lgD][l], Table[lgD][r - (1 << lgD) + 1]);
   }
};

int get(int l, int r, vector<int> & pos, vector<vector<int> > & Tree, sparse_table & RMQ){
    if (l > r) return 0;

    int node = RMQ.get(l,r);
    int p = pos[node];

    Tree[node][0] = get(l, p-1, pos, Tree, RMQ);
    Tree[node][1] = get(p+1, r, pos, Tree, RMQ);

    return node;
}

void dfs1(int i, int & total, vector<int> & val, vector<int> & subSz, vector<vector<int> > & Tree){
    if (i == 0) return;

    
    int ln = Tree[i][0], rn = Tree[i][1];
    
    dfs1(ln, total, val, subSz, Tree);
    dfs1(rn, total, val, subSz, Tree);

    subSz[i] = 1 + subSz[ln] + subSz[rn];
    val[i] = (subSz[ln]+1)*(subSz[rn]+1)*i;

    total += val[i];
}

void dfs2(int i, int total, vector<int> & val, vector<int> & subSz, vector<int> & res, vector<vector<int> > & Tree){
    if (i == 0) return;

    int ln = Tree[i][0], rn = Tree[i][1];
    int ans = total - val[i];

    vector<pi> vec;
    int l=ln, r=rn;
    while (true){
        while ((r < l || l==0) && r!=0){
            vec.push_back({r,1});
            r = Tree[r][0];
        }

        if (l == 0) break;

        vec.push_back({l, 0});
        l = Tree[l][1];
    }

    int sum=0;
    for (int i=vec.size()-1; i>=0; --i){
        auto [nod, d] = vec[i];
        ans -= val[nod];
        ans += (sum+1) * (subSz[Tree[nod][d]]+1) * nod;

        sum += subSz[Tree[nod][d]] + 1;
        
    }

    res[i] = ans;

    dfs2(ln, total - (subSz[rn]+1LL)*i, val, subSz, res, Tree);
    dfs2(rn, total - (subSz[ln]+1LL)*i, val, subSz, res, Tree);
}



void solve(){
   int N; cin >> N;

   vector<int> a(N);
   for (int & x : a) cin >> x;

   vector<int> pos(N+1);
   for (int i=0; i<N; ++i){
       int x = a[i];
       pos[x] = i;
   }

   sparse_table RMQ(a);
   vector<vector<int> > Tree(N+1, vector<int>(2, 0));
   get(0, N-1, pos, Tree, RMQ);

   int total=0;
   vector<int> subSz(N+1, 0), val(N+1, 0);
   dfs1(1, total,  val, subSz, Tree);

   vector<int> res(N+1);
   dfs2(1, total, val, subSz, res, Tree);

   for (int i=0; i<N; ++i){
        cout << res[a[i]] << ' ';
   }
   cout << '\n';
}


signed main() {
   ios::sync_with_stdio(false);
   cin.tie(NULL);

   int T; cin >> T;
   while (T--) solve();
   return 0;
}

// ty google docs for reformatting my code \s