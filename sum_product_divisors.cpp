#include<bits/stdc++.h>
#include<vector>
#include<set>
using namespace std;
# define ll long long
# define ull unsigned long long
# define descending greater<ll> ()
# define Sort(c) sort(c.begin(), c.end()) 
# define RevSort(v) sort(v.begin(), v.end(), greater<ll>())
#define vll vector<ll> 
#define vull vector<ull>
# define MAX_SIZE 100001
# define fl(i, N) for(ll i=0; i<N; i++)
# define fl1(i, N) for(ll i=1; i<=N; i++)
# define endl '\n'
const int mod=1e9+7;
long double eps=1e-5;

ll modularBinaryExponentiation(ll a, ll b) {
    ll res = 1;
    a %= mod;
    while (b > 0) {
        if (b & 1)
            res = (res * a) % mod;
        a = (a * a) % mod;
        b >>= 1;
    }
    return res;
}

int geometricSum(int base, int power){
    ll numerator = (modularBinaryExponentiation(base, power+1)-1+mod)%mod;
    ll denominatorInverse = modularBinaryExponentiation(base-1, mod-2);
    return (numerator*denominatorInverse)%mod; 
}

void solve(){
    int n;
    cin >> n;
    vector<int> x(n), k(n);
    for(int i=0; i<n; i++)
        cin >> x[i] >> k[i];
    ll count = 1;
    
    ll sum = 1; 
    for(int i=0; i<n; i++){
        count = (count*(k[i]+1))%mod;
        sum = (sum * geometricSum(x[i], k[i]))%mod;
    }

    ll product = 1; 
    bool oddExponent = false;
    int positionOfOddExponent;
    for(int i=0; i<n; i++){
        if(k[i]%2){
            oddExponent = true;
            positionOfOddExponent = i;
        }
    }
        if(oddExponent){
            ll outerExponent = 1;
            for(int i = 0; i < n; i++){
                if(i == positionOfOddExponent)
                    outerExponent = ( outerExponent * (k[i]+1)/2)%(mod-1);
                else
                    outerExponent = ( outerExponent * (k[i]+1))%(mod-1);
            }
            for(int i = 0; i < n; i++){
                product = (product * modularBinaryExponentiation(x[i], (k[i]*outerExponent)%(mod-1)))%mod;
            }
        }

        else {
            ll outerExponent = 1;
            for(int i = 0; i < n; i++){
                    outerExponent = ( outerExponent * (k[i]+1))%(mod-1);
            }
            for(int i = 0; i < n; i++){
                product = (product * modularBinaryExponentiation(x[i], ((k[i]/2)*outerExponent)%(mod-1)))%mod;
            }
        }
    cout << count << " " << sum << " " << product << "\n";
}

int main(){
    int t = 1;
    // cin >> t;
    while(t--){
        solve();
    }
    return 0;
}



 

