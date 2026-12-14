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

void merge(vector<int> tree[], int treeNode)
{
    int len1 = tree[2 * treeNode].size();
    int len2 = tree[2 * treeNode + 1].size();
    int index1 = 0, index2 = 0;

    while (index1 < len1 && index2 < len2) {


        if (tree[2 * treeNode][index1]
            > tree[2 * treeNode + 1][index2]) {

            tree[treeNode].push_back(
                tree[2 * treeNode + 1][index2]);
            index2++;
        }
        else {
            tree[treeNode].push_back(
                tree[2 * treeNode][index1]);
            index1++;
        }
    }

    while (index1 < len1) {
        tree[treeNode].push_back(
            tree[2 * treeNode][index1]);
        index1++;
    }

    while (index2 < len2) {
        tree[treeNode].push_back(
            tree[2 * treeNode + 1][index2]);
        index2++;
    }
    return;
}


void buildkro(vector<int> tree[], int* arr, int start, int end,
           int treeNode)
{

    if (start == end) {
        tree[treeNode].push_back(arr[start]);
        return;
    }
    int mid = (start + end) / 2;

    buildkro(tree, arr, start, mid, 2 * treeNode);
    buildkro(tree, arr, mid + 1, end, 2 * treeNode + 1);
    merge(tree, treeNode);
    return;
}


int querykro(vector<int> tree[], int treeNode, int start,
          int end, int left, int right)
{

    if (start > right || end < left) {
        return 0;
    }

    if (start >= left && end <= right) {
        return tree[treeNode].end()
               - upper_bound(tree[treeNode].begin(),
                             tree[treeNode].end(), right);
    }

    int mid = (start + end) / 2;

    int op1 = querykro(tree, 2 * treeNode, start, mid, left,
                    right);

    int op2 = querykro(tree, 2 * treeNode + 1, mid + 1, end,
                    left, right);
    return op1 + op2;
}



void solve(){
   //your code starts from here
   ll n;
   cin>>n;
   vector<int> arr(n);
   for (ll  i = 0; i < n ; i++)
   {
    
    cin>>arr[i];
   }
   

    int next_right[n];

    vector<int> tree[4 * n];

    unordered_map<int, int> ump;
    unordered_map<int,vector<int>> temp;

    for (int i = n - 1; i >= 0; i--) {
        if (ump[arr[i]] == 0) {
            next_right[i] = n;
            ump[arr[i]] = i;
        }
        else {
            next_right[i] = ump[arr[i]];
            ump[arr[i]] = i;
        }
    }

    buildkro(tree, next_right, 0, n - 1, 1);

    for (int i = 0; i < n ; i++)
    {
        temp[arr[i]].push_back(i);
    }

    ll ans = 0;
    for(auto & val:temp){
        auto &vec = val.second;
        int sz = vec.size();
        for (int  i = 0; i < sz ; i++)
        {
            if(i+1<sz){
                int limit = vec[i+1]-1;
                int st =  vec[i]+1;
                int sum = querykro(tree, 1, 0, n - 1,st , limit);
                int len = (limit - (st)+1);
                if(sum == len) ans++;
            }
            if(i+2<sz){
                int limit = vec[i+2]-1;
                int st =  vec[i]+1;
                int sum = querykro(tree, 1, 0, n - 1,st , limit);
                int len = (limit - (st)+1);
                if(sum == len) ans++;
            }
        }
        
    }
    

    cout<<ans<<endl;
}

int main() 
{ 
    ios::sync_with_stdio(0); 
    cin.tie(0); 
    ll T; 
    cin >> T; 
    while (T--) { 
        solve(); 
    } 
    return 0; 
}
