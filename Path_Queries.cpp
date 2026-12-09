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
vector<int> value;
vector<vector<int>> adj;
vector<int> intime,outtime;

void dfs1(int node,int par,int &time,vector<int>&eulertour){
    intime[node] = time++;
    eulertour.push_back(value[node]);
    for(auto val:adj[node]){
        if(par == val) continue;
        dfs1(val,node,time,eulertour);
    }
    outtime[node] = time++;
    eulertour.push_back(-value[node]);

}

vector<ll> seg;

void build(int i,int st,int end,vector<int>&eulertour){
    if(st == end){
        seg[i] = eulertour[st];
        return;
    }
    int mid = st + (end -st)/2;
    build(2*i+1,st,mid,eulertour);
    build(2*i+2,mid+1,end,eulertour);
    seg[i] = seg[2*i+1] + seg[2*i+2];
}

ll query(int i ,int low, int high ,int l ,int r){
    if(low>r || l>high) return 0;

    if(l<=low && high<=r){
        return seg[i];
    }
    int mid = low + (high - low)/2;
    ll left =query(2*i+1,low,mid,l,r);
    ll right = query(2*i+2,mid+1,high,l,r);
    return left + right;

}

void pointUpdate(int i , int l ,int r, int idx,int val){
    if(l ==r){
        seg[i] = val;
        return;
    }
    int mid = l + (r - l)/2;
    if(l<=idx && idx<=mid){
        pointUpdate(2*i+1,l,mid,idx,val);
    }
    else{
        pointUpdate(2*i+2,mid+1,r,idx,val);

    }
    seg[i] = seg[2*i+1] + seg[2*i+2];
}

void solve(){
   //your code starts from here
   ll n,q;
   cin>>n>>q;
   value.assign(n+1,0);
   adj.assign(n+1,{});
   intime.assign(n+1,0);
   outtime.assign(n+1,0);
   vector<int> eulertour;
   for (int  i = 1; i <=n ; i++)
   {
    cin>>value[i];
   }
   for (int  i = 0; i < n-1 ; i++)
   {
    int a,b;
    cin>>a>>b;
    adj[a].push_back(b);
    adj[b].push_back(a);
   }
   int time = 0;
   dfs1(1,-1,time,eulertour);
//    dbg(intime)
//    dbg(outtime);
//    dbg(eulertour)
   int m = eulertour.size();
   seg.assign(4*m+1,0);
   build(0,0,m-1,eulertour);

   for(int i = 0;i<q;i++){
    int a;
    cin>>a;
    if(a == 1){
        int idx,val;
        cin>>idx>>val;
        eulertour[intime[idx]] = val;
        eulertour[outtime[idx]] = -val;
        pointUpdate(0,0,m-1,intime[idx],val);
        pointUpdate(0,0,m-1,outtime[idx],-val);
    }
    else{
        int r;
        cin>>r;
        ll sum = query(0,0,m-1,0,intime[r]);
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
