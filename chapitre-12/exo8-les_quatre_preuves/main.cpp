#include <iostream>
#include <string>
#include <vector>
using namespace std;
int main() {
    string mot,usage;
    int a,b,n,e,h,w;
    cin>>mot>>a>>b>>mot>>n>>e>>mot>>h>>w;
    vector<string>x(h),y(h);
    for(int i=0;i<h;i++)cin>>x[i];
    for(int i=0;i<h;i++)cin>>y[i];
    cin>>mot>>usage;
    int cost=0,fail=0;
    bool stop=false;
    cout<<"1 COMPILATION ";
    cost+=30;
    if(b>a) {
        cout<<"ECHEC +"<<b-a<<"\n";
        fail=1;
        stop=true;
    } else cout<<"OK\n";
    cout<<"2 TESTS ";
    if(stop)cout<<"NON_JOUEE\n"; else {
        cost+=60;
        if(n==0) {
            cout<<"ECHEC AUCUN_TEST\n";
            fail=2;
            stop=true;
        } else if(e>0) {
            cout<<"ECHEC "<<e<<"\n";
            fail=2;
            stop=true;
        } else cout<<"OK "<<n<<"\n";
    }
    cout<<"3 CAPTURES ";
    if(stop)cout<<"NON_JOUEE\n"; else {
        cost+=180;
        int d=0,l=0,c=0;
        for(int i=0;i<h;i++)for(int j=0;j<w;j++)if(x[i][j]!=y[i][j]) {
            d++;
            if(l==0) {
                l=i+1;
                c=j+1;
            }
        }
        if(d) {
            cout<<"ECHEC "<<d<<" "<<l<<" "<<c<<"\n";
            fail=3;
            stop=true;
        } else cout<<"OK\n";
    }
    cout<<"4 USAGE ";
    if(stop)cout<<"NON_JOUEE\n"; else {
        cost+=600;
        if(usage=="PLAINTE") {
            cout<<"ECHEC\n";
            fail=4;
        } else cout<<"OK\n";
    }
    cout<<"COUT "<<cost<<"\n";
    if(fail)cout<<"VERDICT CASSE "<<fail<<"\n"; else cout<<"VERDICT RIEN_CASSE\n";
    return 0;
}
