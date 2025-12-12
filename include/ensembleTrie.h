/**
 * \file ensembleTrie.h
 * \brief Fichier d'entête du type ET_EnsembleTrie
 * \author N. Delestre
 * \version 1.0
*/

#ifndef __ENSEMBLE_TRIE__
#define __ENSEMBLE_TRIE__

#include <stdbool.h>
#include <errno.h>
#include "copieLiberationComparaison.h"
#include "listeChainee.h"

#define ET_ERREUR_MEMOIRE 1
#define ET_ERREUR_INDICE 2
#define ET_ERREUR_ORDRE_INCOMPATIBLE 3
#define ET_ERREUR_FONCTION_COPIE_LIBERATION_COMPARAISON_INCOMPATIBLE 4

typedef struct {
  LC_ListeChainee lesElements;
  unsigned int nbElements;
  bool ordreCroissant;
  CLC_FonctionCopier copier;
  CLC_FonctionLiberer liberer;
  CLC_FonctionComparer comparer;
} ET_EnsembleTrie;

/**
 * \fn ET_EnsembleTrie ET_ensembleTrieVide(bool ordreCroissant,
             CLC_FonctionCopier copier,
             CLC_FonctionLiberer liberer,
             CLC_FonctionComparer comparer)
 * \brief Fonction de création d'un ensemble trié vide
 * \param ordreCroissant l'ordre de tri
 * \param copier la fonction de copie des éléments dans l'ensemble
 * \param liberer la fonction de libération des éléments de l'ensemble
 * \param comparer la fonction de comparaison des éléments de l'ensemble
*/
ET_EnsembleTrie ET_ensembleTrieVide(bool ordreCroissant,
				     CLC_FonctionCopier copier,
				     CLC_FonctionLiberer liberer,
				     CLC_FonctionComparer comparer);

/**
 * \fn unsigned int ET_cardinalite(ET_EnsembleTrie ensembleTrie)
 * \brief Fonction qui retourne le nombre d'éléments dans l'ensemble
 * \param ensembleTrie l'ensemble trié
 * \return unsigned int
*/
unsigned int ET_cardinalite(ET_EnsembleTrie ensembleTrie);

/**
 * \fn bool ET_estMembre(ET_EnsembleTrie ensembleTrie, void *pElement)
 * \brief Fonction qui permet de savoir si un élément est membre de l'ensemble
 * \param ensembleTrie l'ensemble trié
 * \param pElement l'élément à tester
 * \return bool
*/
bool ET_estMembre(ET_EnsembleTrie ensembleTrie, void *pElement);

/**
 * \fn void* ET_obtenirElement(ET_EnsembleTrie ensembleTrie, unsigned int indice)
 * \brief Fonction qui retourne l'élément qui se trouve à l'indice donné
 * \pre l'indice doit être valide sinon errno=ET_ERREUR_INDICE
 * \param ensembleTrie l'ensemble trié
 * \param indice l'indice de l'élément à retourner, le premier élément est à l'indice 0
 * \return void* 
*/
void* ET_obtenirElement(ET_EnsembleTrie ensembleTrie, unsigned int indice);

/**
 * \fn void ET_ajouter(ET_EnsembleTrie *pEnsembleTrie, void *pElement)
 * \brief Fonction qui ajoute un élément dans l'ensemble. Si l'élément est déjà présent, il n'est pas ajouté
 * \post errno=ET_ERREUR_MEMOIRE si pas assez de mémoire
 * \param pEnsembleTrie le pointeur vers l'ensemble trié
 * \param pElement l'élément à ajouter
 * \return void
*/
void ET_ajouter(ET_EnsembleTrie *pEnsembleTrie, void *pElement);

/**
 * \fn void ET_retirer(ET_EnsembleTrie *pEnsembleTrie, void *pElement)
 * \brief Fonction qui retire un élément de l'ensemble. Si l'élément n'est pas présent, il n'est pas retiré
 * \param pEnsembleTrie le pointeur vers l'ensemble trié
 * \param pElement l'élément à retirer
 * \return void
*/
void ET_retirer(ET_EnsembleTrie *pEnsembleTrie, void *pElement);

/**
 * \fn void ET_vider(ET_EnsembleTrie *pEnsembleTrie)
 * \brief Fonction qui vide l'ensemble
 * \param pEnsembleTrie le pointeur vers l'ensemble trié
 * \return void
*/
void ET_vider(ET_EnsembleTrie *pEnsembleTrie);

/**
 * \fn ET_EnsembleTrie ET_copier(ET_EnsembleTrie ensembleTrie)
 * \brief Fonction qui retourne une copie de l'ensemble
 * \post errno=ET_ERREUR_MEMOIRE si pas assez de mémoire
 * \param ensembleTrie l'ensemble trié
 * \return ET_EnsembleTrie
*/
ET_EnsembleTrie ET_copier(ET_EnsembleTrie ensembleTrie);

#endif
  
  
  
