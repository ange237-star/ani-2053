#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
int main() {
    string name,tag,doc,backup,lock;
    int p=0,e=0,r=0;
    while(cin>>name>>tag>>doc>>tag>>backup>>tag>>lock) {
        string action;
        if(lock=="PRIS") {
            action="LECTURE_SEULE";
            r++;
        } else if(backup=="-")action=(doc=="-"?"PLANCHE_VIDE":"OUVRIR_DOCUMENT"); else if(doc=="-") {
            action="PROPOSER SANS_NOM";
            p++;
        } else {
            int d=stoi(doc),b=stoi(backup);
            if(b<=d) {
                action="EFFACER_SECOURS";
                e++;
            } else {
                int diff=b-d;
                cout<<name<<" PROPOSER "<<diff/60<<":"<<setw(2)<<setfill('0')<<diff%60<<"\n";
                p++;
                continue;
            }
        }
        cout<<name<<" "<<action<<"\n";
    }
    cout<<"PROPOSES "<<p<<"\nEFFACES "<<e<<"\nLECTURE_SEULE "<<r<<"\n";
    return 0;
}
