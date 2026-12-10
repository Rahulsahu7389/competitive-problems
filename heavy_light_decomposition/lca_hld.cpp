#include <bits/stdc++.h>
using namespace std;

#define FOR(a, c) for (int(a) = 0; (a) < (c); (a)++) 
#define FORLL(a, c) for (long long(a) = 0; (a) < (c); (a)++) 
#define FORR(a, b, c) for (int(a) = (b); (a) >= (c); (a)--) 
typedef long long int ll; 
typedef vector<int> vi; 
typedef pair<int, int> pi; 
#define all(a) a.begin(),a.end()
#define F first 
#define S second 
#define pb push_back 
#define pob pop_back 
ll MOD = 1e9 + 7;

// ======== DEBUG SYSTEM ========
bool DEBUG_MODE = true;  // toggle before submission

template<typename T> void _print(const T &x) { cerr << x; }
template<typename T1, typename T2> void _print(const pair<T1, T2> &p) { cerr << "{"; _print(p.first); cerr << ","; _print(p.second); cerr << "}"; }
template<typename T> void _print(const vector<T> &v) { cerr << "["; for (auto &i : v) { _print(i); cerr << " "; } cerr << "]"; }
template<typename T> void _print(const set<T> &s) { cerr << "{"; for (auto &i : s) { _print(i); cerr << " "; } cerr << "}"; }
template<typename T> void _print(const multiset<T> &s) { cerr << "{"; for (auto &i : s) { _print(i); cerr << " "; } cerr << "}"; }
template<typename K, typename V> void _print(const map<K, V> &m) { cerr << "{"; for (auto &p : m) { _print(p.first); cerr << "->"; _print(p.second); cerr << " "; } cerr << "}"; }

// Variadic template for multiple args
void dbg_out() { cerr << "\n"; }
template<typename Head, typename... Tail>
void dbg_out(Head H, Tail... T) { _print(H); if(sizeof...(T)) cerr << " | "; dbg_out(T...); }

#define dbg(...) if(DEBUG_MODE){ cerr << "[" << __LINE__ << "] " << #__VA_ARGS__ << " = "; dbg_out(__VA_ARGS__); }

// ======== UTILITY FUNCTIONS ========
template<typename T>
T mod(T a){ return (a<0)? -a : a; }

template<typename T>
T power(T x,T n){
  T pro = 1;
  while(n!=0){
    if(n%2==1) pro *= x;
    x *= x;
    n /= 2;
  }
  return pro;
}

vector<vector<int>>  adj;
vector<int> parent,heavy,depth,head,pos,sizes;
//pos is to get the position of nodes in the linear tree
//head is for the head of the chain just like dsu super parent
int idx;

void dfs1(int node,int par){
    parent[node] = par;
    depth[node] = (par == -1)?(0):(1 + depth[par]);
    for(auto child:adj[node]){
        if(par == child) continue;
        dfs1(child,node);
        sizes[node] += sizes[child];
        //allocating the heavy child among all
        if(sizes[child]>sizes[heavy[node]]){
            heavy[node] = child;//like if the node has child -> child and have more size than other child so allocate it
        }
    }
    sizes[node]++;
}

void dfsHLD(int node,int par,int chain){//here chain is the chain number that we allocate
    head[node] = chain;
    pos[node] = idx++;

    if(heavy[node]!=0){
        dfsHLD(heavy[node],node,chain);
    }
    for(auto c:adj[node]){
        if(c == par || c == heavy[node]) continue;

        dfsHLD(c,node,c);//light child starting the new chain  where they are head themselves(or chain number)
    }

}

int lca(int a,int b){
    while(head[a]!=head[b]){
        if(depth[head[a]]<depth[head[b]]){
            int t = a;a = b;b=t;//swap to smaller one
        }
        a = parent[head[a]];
    }

    if(depth[a]<depth[b]){//as both have same chain so smaller depth one will be lca
        int t = a;a=b;b=t;//switch to smaller one
    }
    return b;
}

void solve(){
   //your code starts from here
   ll n,q;
   cin>>n>>q;
   adj.assign(n+1,{});
   parent.assign(n+1,0);
   parent[1] =-1;
   for (ll  i = 1; i < n ; i++)
   {
    ll a;
    cin>>a;
    adj[i+1].push_back(a);
    adj[a].push_back(i+1);
    parent[i+1] = a;
   }
   sizes.assign(n+1,0);
   pos.assign(n+1,0);
   head.assign(n+1,0);
   depth.assign(n+1,0);
   heavy.assign(n+1,0);
   dfs1(1,-1);

   //calling the dfsHLD
   dfsHLD(1,-1,0);

   while(q--){
    int a,b;
    cin>>a>>b;
    int l = lca(a,b);
    cout<<l<<endl;
   }

}

int main() 
{ 
    ios::sync_with_stdio(0); 
    cin.tie(0); 
    // ll T; 
    // cin >> T; 
    // while (T--) { 
        solve(); 
    // } 
    return 0; 
}
