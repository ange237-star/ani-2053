#include <iostream>
#include <string>
using namespace std;
int main() {
    int I,E=0,t=0,s=0,ok=1,sv=0,err=0;
    string doc,cmd;
    cin>>cmd>>I>>cmd>>doc;
    bool changed=false;
    while(cin>>cmd) {
        if(cmd=="TOUCH")changed=true; else if(cmd=="TICK") {
            int d;
            cin>>d;
            if(d>0) {
                E+=d;
                t+=d;
            }
            if(changed&&E>=I) {
                if(ok) {
                    cout<<t<<" SECOURS\n";
                    sv++;
                    changed=false;
                    E=0;
                } else {
                    cout<<t<<" ECHEC\n";
                    err++;
                }
            }
        } else if(cmd=="CTRL_S") {
            if(ok) {
                cout<<t<<" MANUELLE\n";
                sv++;
                changed=false;
                E=0;
            } else {
                cout<<t<<" MANUELLE_ECHEC\n";
                err++;
            }
        } else if(cmd=="DISQUE") {
            string x;
            cin>>x;
            ok=(x=="OK");
        }
    }
    cout<<"SAUVEGARDES "<<sv<<"\nECHECS "<<err<<"\nEN_ATTENTE "<<(changed?"OUI":"NON")<<"\nSECOURS_NOM ";
    if(doc=="-")cout<<"planche-sans-nom.nkref.auto\n"; else cout<<doc<<".auto\n";
    return 0;
}
