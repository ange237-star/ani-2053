#include <iostream>
#include <string>
#include <vector>
using namespace std;
int main() {
    int k;
    cin>>k;
    vector<string> safe(k);
    for(int i=0;i<k;i++) cin>>safe[i];
    int n;
    cin>>n;
    int purs=0,revoir=0,filets=0;
    vector<string> prets;
    for(int i=0;i<n;i++) {
        string nom;
        int b,t,e;
        cin>>nom>>b;
        bool glue=false,dec=false;
        for(int j=0;j<b;j++) {
            string x;
            cin>>x;
            if(x=="FENETRE"||x=="SOURIS"||x=="CLAVIER"||x=="GPU") glue=true;
            if(x=="DISQUE"||x=="HORLOGE"||x=="RESEAU") dec=true;
        }
        cin>>t;
        vector<string> parts(t);
        for(int j=0;j<t;j++)cin>>parts[j];
        cin>>e;
        string lieu=glue?"GLUE":(dec?"DECOUPER":"FICHIER_PUR");
        if(lieu=="FICHIER_PUR")purs++;
        string touche="INTACT";
        for(int j=0;j<t&&touche=="INTACT";j++)for(int h=0;h<k;h++)if(parts[j]==safe[h]) {
            touche="REVOIR "+parts[j];
            break;
        }
        if(touche!="INTACT")revoir++;
        string filet=e==0?"FILET_D_ABORD":"FILET_EXISTANT";
        if(e==0)filets++;
        cout<<nom<<" "<<lieu<<" "<<touche<<" "<<filet<<"\n";
        if(touche=="INTACT"&&e>0)prets.push_back(nom);
    }
    cout<<"PURS "<<purs<<"\nA_REVOIR "<<revoir<<"\nFILETS_A_POSER "<<filets<<"\nPRETS";
    if(prets.empty())cout<<" AUCUN"; else for(string x:prets)cout<<" "<<x;
    cout<<"\n";
    return 0;
}
