#include <stdlib.h>
#include <limits.h>

#include "ensembleTrie.h"

ET_EnsembleTrie ET_ensembleTrieVide(
    bool ordreCroissant,
    CLC_FonctionCopier copier,
    CLC_FonctionLiberer liberer,
    CLC_FonctionComparer comparer
) 

ET_EnsembleTrie ET_ensembleTrieVide(bool ordreCroissant,CLC_FonctionCopier copier,
CLC_FonctionLiberer liberer,CLC_FonctionComparer comparer){
        ET_ensembleTrie res;
        res.nbElements = 0;
        res.ordreCroissant = ordre;
        res.copier =copier;
        res.liberer = liberer;
        res.comparer = comparer;
        return res;
}


unsigned int ET_cardinalite(ET_EnsembleTrie ensembleTrie) {
    // à remplacer
    return ensembleTrie.nbElements;
}

bool ET_estMembreDeListe(LC_ListeChainee liste,
                         CLC_FonctionComparer comparer,
                         void *pElement) 
{
    LC_ListeChainee courant = liste;
    while (!LC_estVide(courant)) {
        void *elem = LC_obtenirElement(courant);
        if (comparer(elem, pElement) == 0)
            return true;
        courant = LC_obtenirListeSuivante(courant);
    }

    return false;
}

bool ET_estMembre(ET_EnsembleTrie ensembleTrie, void *pElement) {
    return ET_estMembreDeListe(ensembleTrie.lesElements,
                               ensembleTrie.comparer,
                               pElement);
}

void* ET_obtenirElementDeListe(LC_ListeChainee liste, unsigned int indice) {
    // à remplacer : res représente l'élément à l'indice donné
    if (indice==0)
        retrun NULL;
    LC_ListeChainee courant = liste;
    unsigned int j;
    while(j<indice)
    {
        if(LC_estVide(courant))
            return NULL;
    }
    courant = LC_obtenirListeSuivante(courant);
    j++;
    return LC_obtenirElement(courant);
}

void* ET_obtenirElement(ET_EnsembleTrie ensembleTrie, unsigned int indice) {
    return ET_obtenirElementDeListe(ensembleTrie.lesElements, indice);
}

bool ET_insererDansLaListe(LC_ListeChainee *pListe,
                           CLC_FonctionCopier copier,
                           CLC_FonctionComparer comparer,
                           void *pElement) {
    // à compléter : res vaut true si l'élément a été ajouté
    bool res = false;
    LC_ListeChainee* courant = pListe;
    if (LC_estVide(*pListe)) {
        LC_ajouter(pListe, copier(pElement));
        return true;
    }
    while(!LC_estVide(*courant))
    {
        void* e =LC_obtenirElement(courant);
        if(comparer(e,pElement)==0)
            ??????
    }
    courant = LC_obtenirListeSuivante(courant);
    return res;
}

void ET_ajouter(ET_EnsembleTrie *pEnsembleTrie, void *pElement) {
    bool elementAEteAjoute =
        ET_insererDansLaListe(&(pEnsembleTrie->lesElements),
                              pEnsembleTrie->copier,
                              pEnsembleTrie->comparer,
                              pElement);

    if (elementAEteAjoute) {
        pEnsembleTrie->nbElements++;
    }
}

bool ET_retirerALaListe(LC_ListeChainee *pListe,
                        CLC_FonctionLiberer liberer,
                        CLC_FonctionComparer comparer,
                        void *pElement) {
    // à compléter : res vaut true si l'élément a été retiré
    bool res = false;
    LC_ListeChainee* courant = pListe;
    while(!LC_estVide(*courant))
    {
        void* e = LC_obtenirElement(*courant);
        if(comparer(e,pElement)==0){
            LC_supprimerPremier(courant, liberer);
            res = true;
        }
    }
    courant = LC_obtenirListeSuivante(courant);
    return res;
}

void ET_retirer(ET_EnsembleTrie *pEnsembleTrie, void *pElement) {
    bool elementEtaitPresent =
        ET_retirerALaListe(&(pEnsembleTrie->lesElements),
                           pEnsembleTrie->liberer,
                           pEnsembleTrie->comparer,
                           pElement);

    if (elementEtaitPresent) {
        pEnsembleTrie->nbElements--;
    }
}

void ET_vider(ET_EnsembleTrie *pEnsembleTrie) {
    while (!LC_estVide(pEnsembleTrie->lesElements)) {
        void* e = LC_obtenirElement(pEnsembleTrie->lesElements);
        pEnsembleTrie->liberer(element);
    
}

ET_EnsembleTrie ET_copier(ET_EnsembleTrie ensembleTrie) {
    // à remplacer
    ????
    return res;
}
