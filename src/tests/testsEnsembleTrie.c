#include <stdio.h>
#include <stdlib.h>
#include <CUnit/Basic.h>
#include <stdbool.h>
#include "ensembleTrie.h"
#include "copieLiberationComparaisonInt.h"

int init_suite_success(void) { 
  return 0; 
}

int clean_suite_success(void) { 
  return 0; 
}

void test_estMembre_ensemble_vide() {
  ET_EnsembleTrie ensembleTrie = ET_ensembleTrieVide(true, CLCI_copier, CLCI_liberer, CLCI_comparer);
  int element = 1;
  CU_ASSERT_FALSE(ET_estMembre(ensembleTrie, &element));
}

void test_EstMembre_element_present() {
  ET_EnsembleTrie ensembleTrie = ET_ensembleTrieVide(true, CLCI_copier, CLCI_liberer, CLCI_comparer);
  int element = 1;
  ET_ajouter(&ensembleTrie, &element);
  CU_ASSERT_TRUE(ET_estMembre(ensembleTrie, &element));
}

void test_EstMembre_element_absent() {
  ET_EnsembleTrie ensembleTrie = ET_ensembleTrieVide(true, CLCI_copier, CLCI_liberer, CLCI_comparer);  
  int element1 = 1;
  int element2 = 2;
  ET_ajouter(&ensembleTrie, &element1);
  CU_ASSERT_FALSE(ET_estMembre(ensembleTrie, &element2));
}

void test_cardinalite_ensemble_vide() {
  ET_EnsembleTrie ensembleTrie = ET_ensembleTrieVide(true, CLCI_copier, CLCI_liberer, CLCI_comparer);
  CU_ASSERT_EQUAL(ET_cardinalite(ensembleTrie), 0);
}

void test_cardinalite_apresAjout() {
  ET_EnsembleTrie ensembleTrie = ET_ensembleTrieVide(true, CLCI_copier, CLCI_liberer, CLCI_comparer);  
  int element = 1;
  ET_ajouter(&ensembleTrie, &element);
  CU_ASSERT_EQUAL(ET_cardinalite(ensembleTrie), 1);
}

void test_obtenirElement_indiceTropGrand() {
  ET_EnsembleTrie ensembleTrie = ET_ensembleTrieVide(true, CLCI_copier, CLCI_liberer, CLCI_comparer);
  int element = 1;
  CU_ASSERT_PTR_NULL(ET_obtenirElement(ensembleTrie, element));
  CU_ASSERT_EQUAL(errno, ET_ERREUR_INDICE);
}

void test_egalite(int* res, int valeur) {
  if (res != NULL) {
    CU_ASSERT_EQUAL(*res, valeur);
  } else {
    CU_FAIL("ET_obtenirElement a renvoyé NULL");
  }
}

void test_obtenirElement_apresAjout() {
  ET_EnsembleTrie ensembleTrie = ET_ensembleTrieVide(true, CLCI_copier, CLCI_liberer, CLCI_comparer);
  int element = 1;
  ET_ajouter(&ensembleTrie, &element);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 0), element);
}

void test_obtenirElement_apresAjoutDansOrdre_croissant() {
  ET_EnsembleTrie ensembleTrie = ET_ensembleTrieVide(true, CLCI_copier, CLCI_liberer, CLCI_comparer);
  int element1 = 1;
  int element2 = 2;
  int element3 = 3;
  ET_ajouter(&ensembleTrie, &element1);
  ET_ajouter(&ensembleTrie, &element2);
  ET_ajouter(&ensembleTrie, &element3);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 0), element1);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 1), element2);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 2), element3);
}

void test_obtenirElement_apresAjoutDansOrdre_decroissant() {
  ET_EnsembleTrie ensembleTrie = ET_ensembleTrieVide(false, CLCI_copier, CLCI_liberer, CLCI_comparer);
  int element1 = 1;
  int element2 = 2;
  int element3 = 3;
  ET_ajouter(&ensembleTrie, &element3);
  ET_ajouter(&ensembleTrie, &element2);
  ET_ajouter(&ensembleTrie, &element1);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 0), element3);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 1), element2);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 2), element1);
}

void test_obtenirElement_apresAjoutOrdreInverse_croissant() {
  ET_EnsembleTrie ensembleTrie = ET_ensembleTrieVide(true, CLCI_copier, CLCI_liberer, CLCI_comparer);
  int element1 = 1;
  int element2 = 2;
  int element3 = 3;
  ET_ajouter(&ensembleTrie, &element3);
  ET_ajouter(&ensembleTrie, &element2);
  ET_ajouter(&ensembleTrie, &element1);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 0), element1);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 1), element2);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 2), element3);
}

void test_obtenirElement_apresAjoutOrdreInverse_decroissant() {
  ET_EnsembleTrie ensembleTrie = ET_ensembleTrieVide(false, CLCI_copier, CLCI_liberer, CLCI_comparer);
  int element1 = 1;
  int element2 = 2;
  int element3 = 3;
  ET_ajouter(&ensembleTrie, &element1);
  ET_ajouter(&ensembleTrie, &element2);
  ET_ajouter(&ensembleTrie, &element3);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 0), element3);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 1), element2);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 2), element1);
}

void test_obtenirElement_apresAjoutDesordre_croissant() {
  ET_EnsembleTrie ensembleTrie = ET_ensembleTrieVide(true, CLCI_copier, CLCI_liberer, CLCI_comparer);
  int element1 = 1;
  int element2 = 2;
  int element3 = 3;
  ET_ajouter(&ensembleTrie, &element2);
  ET_ajouter(&ensembleTrie, &element3);
  ET_ajouter(&ensembleTrie, &element1);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 0), element1);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 1), element2);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 2), element3);
}

void test_obtenirElement_apresAjoutDesordre_decroissant() {
  ET_EnsembleTrie ensembleTrie = ET_ensembleTrieVide(false, CLCI_copier, CLCI_liberer, CLCI_comparer);
  int element1 = 1;
  int element2 = 2;
  int element3 = 3;
  ET_ajouter(&ensembleTrie, &element3);
  ET_ajouter(&ensembleTrie, &element1);
  ET_ajouter(&ensembleTrie, &element2);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 0), element3);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 1), element2);
  test_egalite((int*)ET_obtenirElement(ensembleTrie, 2), element1);
}

void test_cardinalite_retirerElement_ensemble_vide() {
  ET_EnsembleTrie ensembleTrie = ET_ensembleTrieVide(true, CLCI_copier, CLCI_liberer, CLCI_comparer);
  int element = 1;
  ET_retirer(&ensembleTrie, &element);
  CU_ASSERT_EQUAL(ET_cardinalite(ensembleTrie), 0);
}

void test_cardinalite_retirerElement_element_present() {
  ET_EnsembleTrie ensembleTrie = ET_ensembleTrieVide(true, CLCI_copier, CLCI_liberer, CLCI_comparer);
  int element1 = 1;
  int element2 = 2;
  int element3 = 3;
  ET_ajouter(&ensembleTrie, &element1);
  ET_ajouter(&ensembleTrie, &element2);
  ET_ajouter(&ensembleTrie, &element3);
  ET_retirer(&ensembleTrie, &element1);
  CU_ASSERT_EQUAL(ET_cardinalite(ensembleTrie), 2);
}

void test_cardinalite_retirerElement_element_absent() {
  ET_EnsembleTrie ensembleTrie = ET_ensembleTrieVide(true, CLCI_copier, CLCI_liberer, CLCI_comparer);
  int element1 = 1;
  int element2 = 2;
  ET_ajouter(&ensembleTrie, &element1);
  ET_retirer(&ensembleTrie, &element2);
  CU_ASSERT_EQUAL(ET_cardinalite(ensembleTrie), 1);
}

void test_estPresent_retirerElement_element_present() {
  ET_EnsembleTrie ensembleTrie = ET_ensembleTrieVide(true, CLCI_copier, CLCI_liberer, CLCI_comparer);  
  int element1 = 1;
  int element2 = 2;
  ET_ajouter(&ensembleTrie, &element1);
  ET_ajouter(&ensembleTrie, &element2);
  ET_retirer(&ensembleTrie, &element1);
  CU_ASSERT_FALSE(ET_estMembre(ensembleTrie, &element1));
}

void test_copier_cardinalite() {
  ET_EnsembleTrie ensembleTrie1 = ET_ensembleTrieVide(true, CLCI_copier, CLCI_liberer, CLCI_comparer);
  ET_EnsembleTrie ensembleTrie2;
  int element1 = 1;
  int element2 = 2;
  ET_ajouter(&ensembleTrie1, &element1);
  ET_ajouter(&ensembleTrie1, &element2);
  ensembleTrie2 = ET_copier(ensembleTrie1);
  CU_ASSERT_EQUAL(ET_cardinalite(ensembleTrie2), 2);
}

void test_copier_elements() {
  ET_EnsembleTrie ensembleTrie1 = ET_ensembleTrieVide(true, CLCI_copier, CLCI_liberer, CLCI_comparer);
  ET_EnsembleTrie ensembleTrie2;
  int element1 = 1;
  int element2 = 2;
  ET_ajouter(&ensembleTrie1, &element1);
  ET_ajouter(&ensembleTrie1, &element2);
  ensembleTrie2 = ET_copier(ensembleTrie1);
  test_egalite((int*)ET_obtenirElement(ensembleTrie2, 0), element1);
  test_egalite((int*)ET_obtenirElement(ensembleTrie2, 1), element2);
}

int main(int argc, char** argv){
  CU_pSuite pSuiteBoiteNoire = NULL;

  /* initialisation du registre de tests */
  if (CUE_SUCCESS != CU_initialize_registry())
    return CU_get_error();

  /* ajout d'une suite de test */
  pSuiteBoiteNoire = CU_add_suite("Tests 'boite noire' du type EnsembleTrie", init_suite_success, clean_suite_success);
  if (NULL == pSuiteBoiteNoire) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  /* Ajout des tests à la suite de tests sur fonction privees */
  if (
      (NULL == CU_add_test(pSuiteBoiteNoire, "ET_cardinalite d'un ensemble vide", test_cardinalite_ensemble_vide))
      || (NULL == CU_add_test(pSuiteBoiteNoire, "ET_cardinalite apres ajout", test_cardinalite_apresAjout))
      || (NULL == CU_add_test(pSuiteBoiteNoire, "ET_estMembre d'un ensemble vide", test_estMembre_ensemble_vide))
      || (NULL == CU_add_test(pSuiteBoiteNoire, "ET_estMembre d'un ensemble non vide avec element present", test_EstMembre_element_present))
      || (NULL == CU_add_test(pSuiteBoiteNoire, "ET_estMembre d'un ensemble non vide avec element absent", test_EstMembre_element_absent))
      || (NULL == CU_add_test(pSuiteBoiteNoire, "ET_obtenirElement d'un ensemble vide", test_obtenirElement_indiceTropGrand))
      || (NULL == CU_add_test(pSuiteBoiteNoire, "ET_obtenirElement d'un ensemble non vide", test_obtenirElement_apresAjout))
      || (NULL == CU_add_test(pSuiteBoiteNoire, "ET_obtenirElement d'un ensemble non vide avec ajout dans ordre (croissant)", test_obtenirElement_apresAjoutDansOrdre_croissant))
      || (NULL == CU_add_test(pSuiteBoiteNoire, "ET_obtenirElement d'un ensemble non vide avec ajout dans ordre inverse (croissant)", test_obtenirElement_apresAjoutOrdreInverse_croissant))
      || (NULL == CU_add_test(pSuiteBoiteNoire, "ET_obtenirElement d'un ensemble non vide avec ajout dans desordre (croissant)", test_obtenirElement_apresAjoutDesordre_croissant))
      || (NULL == CU_add_test(pSuiteBoiteNoire, "ET_obtenirElement d'un ensemble non vide avec ajout dans ordre (decroissant)", test_obtenirElement_apresAjoutDansOrdre_decroissant))
      || (NULL == CU_add_test(pSuiteBoiteNoire, "ET_obtenirElement d'un ensemble non vide avec ajout dans ordre inverse (decroissant)", test_obtenirElement_apresAjoutOrdreInverse_decroissant))
      || (NULL == CU_add_test(pSuiteBoiteNoire, "ET_obtenirElement d'un ensemble non vide avec ajout dans desordre (decroissant)", test_obtenirElement_apresAjoutDesordre_decroissant))
      || (NULL == CU_add_test(pSuiteBoiteNoire, "ET_cardinalite apres retrait d'un element absent", test_cardinalite_retirerElement_element_absent))
      || (NULL == CU_add_test(pSuiteBoiteNoire, "ET_cardinalite apres retrait d'un element present", test_cardinalite_retirerElement_element_present))
      || (NULL == CU_add_test(pSuiteBoiteNoire, "ET_cardinalite apres retrait d'un element dans un ensemble vide", test_cardinalite_retirerElement_ensemble_vide))
      || (NULL == CU_add_test(pSuiteBoiteNoire, "ET_estMembre apres retrait d'un element present", test_estPresent_retirerElement_element_present))
      || (NULL == CU_add_test(pSuiteBoiteNoire, "ET_copier cardinalite", test_copier_cardinalite))
      || (NULL == CU_add_test(pSuiteBoiteNoire, "ET_copier elements", test_copier_elements))
      )
    {
      CU_cleanup_registry();
      return CU_get_error();
    }
  
  /* Lancement des tests */
  CU_basic_set_mode(CU_BRM_VERBOSE);
  CU_basic_run_tests();
  printf("\n");
  CU_basic_show_failures(CU_get_failure_list());
  printf("\n\n");

  /* Nettoyage du registre */
  CU_cleanup_registry();
  return CU_get_error();
}
