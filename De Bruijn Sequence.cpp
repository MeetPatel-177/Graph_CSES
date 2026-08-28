/**
 *    author:  Meet
 *    created: 25.08.2026 16:14:56
**/
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;
template <typename T>
using ordered_set = tree<T,null_type,less<T>,rb_tree_tag,tree_order_statistics_node_update>;
// order_of_key(k) : no. of elements < k
// *find_by_order(i) : value at index i (0-based)

#define ll long long int
const ll INF = 4e18;
const ll M = 1e9 + 7;
//const ll M = 998244353;
#define PI acos(-1)

#define whole(x) (x).begin(), (x).end()

#define yes cout << "YES\n"
#define no cout << "NO\n"

void dfs(string node, ll k, string& alphabets, unordered_set<string>& seen, vector<ll>& edges) {
    for(ll i=0; i<k; ++i) {
        string next = node + alphabets[i];
        if(seen.count(next)) continue;

        seen.insert(next);
        dfs(next.substr(1), k, alphabets, seen, edges);
        //push only after whole node is explored (processed) means while backtracking and at the end reverse the whole order to get the correct answer
        edges.push_back(i);
    }
}

string deBruijn(ll n, ll k) {
    string alphabets;
    for(ll i=0; i<k; ++i) alphabets.push_back((char)(i + '0'));

    unordered_set<string> seen;
    vector<ll> edges;

    string startingNode = string(n-1, alphabets[0]);
    dfs(startingNode, k, alphabets, seen, edges);

    ll sz = edges.size();
    string s;
    for(ll i=0; i<sz; ++i) {
        s.push_back(alphabets[edges[i]]);
    }

    //for startingNode also the same logic applies like we havve processed all the outgoing edges for startingNode and then we push it (while backtracking) same logic is there for pushing it at the end
    s += startingNode;
    
    return s;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    
    //hierholzer's algorithm 
    ll n;
    cin >> n;

    string s = deBruijn(n, 2);

    //whole heirholzer's algo produces output in reverse order so reverse once again
    reverse(whole(s));

    cout << s << "\n";
    return 0;
}