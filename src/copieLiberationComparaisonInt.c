#include <stdlib.h>
#include "copieLiberationComparaisonInt.h"

void* CLCI_copier(void* pInt) {
    int* pIntCopie = (int*)malloc(sizeof(int));
    *pIntCopie = *(int*)pInt;
    return pIntCopie;
}

void CLCI_liberer(void* pInt) {
    free(pInt);
}

int CLCI_comparer(void* pInt1,void* pInt2) {
    return *(int*)pInt1 - *(int*)pInt2;
}
