#include <iostream>
#include <string>
using namespace std;
int main() {
    string mot,mode,doc;
    int I;
    cin>>mot>>mode>>mot>>I>>mot>>doc;
    string path=doc;
    int total=0,savedDoc=0,E=0,last=0;
    bool dirty=false,star=false,done=false;
    int s;
    string ev;
    while(cin>>s>>ev) {
        if(done)break;
        while(last<s) {
            last++;
            E++;
            if(dirty&&E>=I) {
                string backup=path+".auto";
                cout<<last<<" AUTO "<<backup<<" "<<total<<"\n";
                dirty=false;
                E=0;
                if(mode=="NAIF") {
                    path=backup;
                    star=false;
                }
            }
        }
        last=s;
        if(ev=="FIN") {
            done=true;
            break;
        }
        if(ev=="CHANGE") {
            total++;
            dirty=true;
            star=true;
        } else if(ev=="CTRL_S") {
            cout<<s<<" MANUEL "<<path<<" "<<total<<"\n";
            savedDoc=total;
            dirty=false;
            star=false;
            E=0;
        }
    }
    cout<<"FIN "<<last<<"\nCHEMIN_COURANT "<<path<<"\nETOILE "<<(star?"OUI":"NON")<<"\nDOCUMENT "<<savedDoc<<" SUR "<<total<<"\nHORS_DOCUMENT "<<total-savedDoc<<"\n";
    return 0;
}
