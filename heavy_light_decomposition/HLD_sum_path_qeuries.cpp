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
vector<int> parent,heavy,depth,head,pos,sizes,lt,value;
//pos is to get the position of nodes in the linear tree
//head is for the head of the chain just like dsu super parent
int idx,n;
//lt - linear tree that stores the value of node which is present at index idx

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
    lt[idx] = value[node];
    pos[node] = idx++;

    if(heavy[node]!=0){
        dfsHLD(heavy[node],node,chain);
    }
    for(auto c:adj[node]){
        if(c == par || c == heavy[node]) continue;

        dfsHLD(c,node,c);//light child starting the new chain  where they are head themselves(or chain number)
    }

}
// segment tree part
vector<ll> seg;
void build(int ind, int low, int high) {
    if (low == high) {
        seg[ind] = lt[low];
        return;
    }

    int mid = (low + high) / 2;

    build(2*ind + 1, low, mid);
    build(2*ind + 2, mid + 1, high);

    seg[ind] = seg[2*ind + 1] + seg[2*ind + 2];
}

// range sum query
ll querySum(int ind, int low, int high, int l, int r) {

    // no overlap
    if (r < low || high < l)
        return 0;

    // complete overlap
    if (low >= l && high <= r)
        return seg[ind];

    int mid = (low + high) / 2;

    ll left  = querySum(2*ind + 1, low, mid, l, r);
    ll right = querySum(2*ind + 2, mid + 1, high, l, r);

    return left + right;
}

// point update : a[pos] += val
void pointUpdate(int ind, int low, int high, int pos, int val) {

    if (low == high) {
        seg[ind] = val;
        return;
    }

    int mid = (low + high) / 2;

    if (pos <= mid)
        pointUpdate(2*ind + 1, low, mid, pos, val);
    else
        pointUpdate(2*ind + 2, mid + 1, high, pos, val);

    seg[ind] = seg[2*ind + 1] + seg[2*ind + 2];
}

ll getSumOfPath(int a,int b){
    ll sum = 0;
    while(head[a]!=head[b]){
        if(depth[head[a]]<depth[head[b]]){
            int t = a;a = b;b=t;//swap to smaller one
        }
        sum += querySum(0,0,n-1,pos[head[a]],pos[a]);//getting the sum from top(head of the chain) to the lower node
        a = parent[head[a]];
    }

    if(depth[a]<depth[b]){//as both have same chain so smaller depth one will be the lower index for segment tree
        int t = a;a=b;b=t;//switch to smaller one
    }
    //both a and b are on the same chain now so linear it is so get the sum directly (b is by default smaller)
    sum += querySum(0,0,n-1,pos[b],pos[a]);
    return sum;
}




void solve(){
   //your code starts from here
   ll q;
   cin>>n>>q;
   adj.assign(n+1,{});
   parent.assign(n+1,0);
   parent[1] =-1;
   value.assign(n+1,0);
   for (int  i = 1; i <=n ; i++)
   {
    cin>>value[i];
   }
   
   for (ll  i = 0; i <n-1; i++)
   {
    ll a,b;
    cin>>a>>b;
    adj[a].push_back(b);
    adj[b].push_back(a);
   }
   sizes.assign(n+1,0);
   pos.assign(n+1,0);
   head.assign(n+1,0);
   depth.assign(n+1,0);
   heavy.assign(n+1,0);
   lt.assign(n+1,0);
   dfs1(1,-1);
//    dbg("here")

   //calling the dfsHLD
   // 3. Reset idx and pass 1 (not 0) as the root's chain head
    idx = 0;
    dfsHLD(1, -1, 0);


   seg.assign(4*n+1,0);
   build(0,0,n-1);
   
   while(q--){
    int a;
    cin>>a;
    if(a ==1){
        int s,x;
        cin>>s>>x;
        lt[pos[s]] = x;//changing the value of node x in lt
        pointUpdate(0,0,n-1,pos[s],x);

    }
    else{
        int v;
        cin>>v;
        ll sum = getSumOfPath(1,v);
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
