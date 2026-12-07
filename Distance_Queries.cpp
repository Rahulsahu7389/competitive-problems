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
vector<vector<int>> ancestor;

ll row,col;

void build(vector<int>&parent){
    for (ll  i = 1; i < row ; i++)
    {
        ancestor[i][0] = parent[i];
    }

    for (ll  j  = 1; j  < col ; j++)
    {
        for (ll  i = 1; i < row ; i++)
        {
            if(ancestor[i][j-1]==-1) continue;
            ancestor[i][j] = ancestor[ancestor[i][j-1]][j-1];
        }
        
    }
    
    
}

int getancestor(int node,int k){
    for (ll  i = 0; i < col ; i++)
    {
        if(k&(1<<i)){
            node = ancestor[node][i];
            if(node ==-1) return -1;
        }
    }
    return node;
    
}
vector<int>depth;
void dfs(int node,int par,int d,vector<vector<int>> &adj,vector<int>&parent){
    depth[node] = d;
    parent[node] = par;
    for(auto val:adj[node]){
        if(par == val) continue;
        dfs(val,node,d+1,adj,parent);
    }
}

int getlca(int a, int b){
    int deptha = depth[a];
    int depthb = depth[b];
    
    if(deptha<depthb){
        int diff = abs(deptha - depthb);
        b = getancestor(b,diff);
    }
    if(deptha>depthb){
        int diff = abs(deptha - depthb);
        a = getancestor(a,diff);
    }
    if(a == b) return a;
    // dbg("hre")
    for (int i = col  - 1; i >= 0; i--)
    {
        if(ancestor[a][i]==-1) continue;
        if(ancestor[a][i]!=ancestor[b][i]){
            a = ancestor[a][i];
            b= ancestor[b][i];
        }
    }
    return ancestor[a][0];
    
    
}

void solve(){
   //your code starts from here
   ll n,q;
   cin>>n>>q;
   vector<vector<int>> adj(n+1);
   vector<int> parent(n+1,0);
   
   parent[1] =-1;
   for (ll  i = 0; i < n-1 ; i++)
   {
    ll a,b;
    cin>>a>>b;
    adj[a].push_back(b);
    adj[b].push_back(a);
    
   }
   depth.assign(n+1,0);
   
   dfs(1,-1,0,adj,parent);
//    dbg(depth)
   row = n+1;
   col = log2(n)+1;
   ancestor.assign(row,vector<int>(col,-1));
   build(parent);
//    dbg(ancestor)
//    dbg(adj)
   for (ll  i = 0; i < q ; i++)
   {
    ll a,b;
    cin>>a>>b;
    int lca = getlca(a,b);
    if(lca == a || lca == b){
        int sum = abs(depth[a] - depth[b]);
        cout<<sum<<endl;
    } 
    else{
        int sum = abs(depth[a] - depth[lca]) + abs(depth[b] - depth[lca]);
        cout<<sum<<endl;
    }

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
