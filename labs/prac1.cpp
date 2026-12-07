#include<bits/stdc++.h>
using namespace std;
using ll = long long;

class Node{
    public:
    Node * left,*right;
    int key;
    Node(int k){
        left = right = NULL;
        key = k;
    }
};

Node* lca(Node* root, int p, int q) {
    if (root == NULL) return NULL;

    if (root->key == p || root->key == q)
        return root;

    Node* left = lca(root->left, p, q);
    Node* right = lca(root->right, p, q);

    if (left && right) return root;

    return left ? left : right;
}

Node * maketree(vector<ll>&v){
    int n = v.size();
    queue<pair<Node * , int>> q;
    Node * root = new Node(v[0]);
    q.push({root,0});
    while(!q.empty()){
        int i = q.front().second;
        Node * t  = q.front().first;
        q.pop();
        int l = 2*i +1;
        int r = 2*i + 2;
        if(l<n){
            t->left = new Node(v[l]);
            q.push({t->left,2*i+1});
        }
        if(r<n){
            t->right = new Node(v[r]);
            q.push({t->right,2*i+2});
        }
    }
    return root;
}



int main(){

    ll n;
    cin>>n;
    vector<ll> v(n);
    for (ll  i = 0; i < n ; i++)
    {
        cin>>v[i];
    }
    Node * root = maketree(v);
    Node * t = lca(root,4,6);
    cout<<t->key<<endl;
    

    return 0;
}