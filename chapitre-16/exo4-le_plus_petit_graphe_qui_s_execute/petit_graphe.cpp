#include <iostream>
#include <map>
#include <string>
#include "NKGraph/NkGraphDocument.h"

using namespace nkentseu;
using namespace nkentseu::graph;

static float EvaluerPlan(const NkNodeGraph &g, const NkEvalPlan &plan, NkNodeId idAdd, NkNodeId idAff) {
	NkVector<float32> valeursEtape;
	for (uint32 i = 0; i < plan.steps.Size(); ++i)
		valeursEtape.PushBack(0.f);

	float affiche = 0.f;
	for (uint32 i = 0; i < plan.steps.Size(); ++i) {
		const NkEvalStep &st = plan.steps[i];
		const NkNode *n = g.Find(st.node);
		if (!n)
			continue;

		std::map<int32, float> entreeValeur;
		for (uint32 k = 0; k < st.inputs.Size(); ++k) {
			const NkEvalInput &in = st.inputs[k];
			float v = 0.f;
			if (in.srcStep != NK_EVAL_NO_SOURCE && in.srcStep < valeursEtape.Size()) {
				v = valeursEtape[in.srcStep];
			} else if (in.dstSocket >= 0 && in.dstSocket < (int32)n->sockets.Size()) {
				const NkGraphValue *def = g.SocketDefault(st.node, n->sockets[(uint32)in.dstSocket].name.CStr(), NkSocketDir::Input);
				if (def && def->IsSet() && def->numbers.Size() > 0)
					v = def->numbers[0];
			}
			entreeValeur[in.dstSocket] = v;
		}

		if (n->id == idAdd) {
			const int32 sA = n->FindSocket("A", NkSocketDir::Input);
			const int32 sB = n->FindSocket("B", NkSocketDir::Input);
			valeursEtape[i] = entreeValeur[sA] + entreeValeur[sB];
		} else if (n->id == idAff) {
			const int32 sT = n->FindSocket("texte", NkSocketDir::Input);
			affiche = entreeValeur[sT];
			valeursEtape[i] = affiche;
		}
	}
	return affiche;
}

static float AdditionSeule(const NkNodeGraph &g, NkNodeId idAdd) {
	float a = 0.f, b = 0.f;
	const NkGraphValue *da = g.SocketDefault(idAdd, "A", NkSocketDir::Input);
	const NkGraphValue *db = g.SocketDefault(idAdd, "B", NkSocketDir::Input);
	if (da && da->IsSet() && da->numbers.Size() > 0) a = da->numbers[0];
	if (db && db->IsSet() && db->numbers.Size() > 0) b = db->numbers[0];
	return a + b;
}

int main() {
	NkGraphDocument doc;
	uint32 gi = doc.AddGraph("principal");
	doc.SetRoot(gi);
	NkNodeGraph &g = doc.GraphAt(gi);

	NkTypeId tReel = g.RegisterType("reel");
	NkTypeId tTexte = g.RegisterType("texte");

	NkNodeId idEvt = g.AddNode("evenement", "evenement");
	g.AddSocket(idEvt, "apres", tReel, NkSocketDir::Output, NkSocketFamily::Exec);

	NkNodeId idAdd = g.AddNode("addition", "addition");
	g.AddSocket(idAdd, "A", tReel, NkSocketDir::Input, NkSocketFamily::Data);
	g.AddSocket(idAdd, "B", tReel, NkSocketDir::Input, NkSocketFamily::Data);
	g.AddSocket(idAdd, "resultat", tReel, NkSocketDir::Output, NkSocketFamily::Data);
	g.SetSocketDefault(idAdd, "A", NkSocketDir::Input, NkValueReal(tReel, 2.f));
	g.SetSocketDefault(idAdd, "B", NkSocketDir::Input, NkValueReal(tReel, 3.f));

	NkNodeId idAff = g.AddNode("afficher", "afficher");
	g.AddSocket(idAff, "avant", tReel, NkSocketDir::Input, NkSocketFamily::Exec);
	g.AddSocket(idAff, "texte", tTexte, NkSocketDir::Input, NkSocketFamily::Data);

	NkLinkError e1 = g.Connect(idEvt, "apres", idAff, "avant");
	NkLinkError e2 = g.Connect(idAdd, "resultat", idAff, "texte");
	NkEvalPlan plan;
	NkPlanError ep = doc.BuildPlan(plan);

	std::cout << "Connect apres->avant : " << NkLinkErrorName(e1) << "\n";
	std::cout << "Connect resultat->texte : " << NkLinkErrorName(e2) << "\n";
	std::cout << "BuildPlan : " << NkPlanErrorName(ep) << "\n";
	std::cout << "Etapes du plan : " << plan.Size() << "\n";

	float x = EvaluerPlan(g, plan, idAdd, idAff);
	float y = AdditionSeule(g, idAdd);
	std::cout << "par le graphe : " << x << "\n";
	std::cout << "le noeud seul : " << y << "\n";

	// Correction (dans le programme uniquement, sans toucher au depot du moteur) :
	// autoriser la conversion dirigee reel -> texte qui manque au lien resultat -> texte.
	g.AllowConversion(tReel, tTexte);
	NkLinkError e3 = g.Connect(idAdd, "resultat", idAff, "texte");
	NkEvalPlan plan2;
	NkPlanError ep2 = doc.BuildPlan(plan2);
	float z = (ep2 == NkPlanError::Ok) ? EvaluerPlan(g, plan2, idAdd, idAff) : 0.f;

	std::cout << "Connect resultat->texte (apres correction) : " << NkLinkErrorName(e3) << "\n";
	std::cout << "BuildPlan (apres correction) : " << NkPlanErrorName(ep2) << "\n";
	std::cout << "apres correction : " << z << "\n";

	return 0;
}
