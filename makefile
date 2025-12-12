SRCDIR=src
LIBDIR=lib
BINDIR=bin
TESTDIR=tests
INCLUDEDIR=include
DOCDIR=doc
CC = gcc
AR = ar
CFLAGS=-Wall -pedantic -g
LDFLAGS=-lcunit -lm -lc
TESTS = $(TESTDIR)/testsEnsembleTrie

all :   $(TESTS)

$(TESTS) :  $(LIBDIR)/liblisteChainee.a $(LIBDIR)/libensembleTrie.a $(SRCDIR)/copieLiberationComparaisonInt.o $(SRCDIR)/$(TESTDIR)/testsEnsembleTrie.o
	$(CC)  -o $@  -Llib  $(SRCDIR)/$(TESTDIR)/testsEnsembleTrie.o $(SRCDIR)/copieLiberationComparaisonInt.o -lensembleTrie -llisteChainee $(LDFLAGS)   

$(LIBDIR)/liblisteChainee.a : $(SRCDIR)/listeChainee.o
	$(AR)  -r $@  $^

$(LIBDIR)/libensembleTrie.a : $(SRCDIR)/ensembleTrie.o
	$(AR)  -r $@  $^

$(SRCDIR)/%.o : $(SRCDIR)/%.c
	$(CC) -o $@ -c $< $(CFLAGS) -I$(INCLUDEDIR)  

$(SRCDIR)/$(TESTDIR)/%.o : $(SRCDIR)/$(TESTDIR)/%.c
	$(CC) -o $@ -c $< $(CFLAGS) -I$(INCLUDEDIR) 

clean :
	rm -rf ./$(BINDIR)/*
	rm -rf ./$(TESTDIR)/*
	rm -rf ./$(LIBDIR)/*
	rm -rf ./$(SRCDIR)/*.o
	rm -rf ./$(SRCDIR)/*.o ./$(SRCDIR)/$(TESTDIR)/*.o
	rm -rf ./$(DOCDIR)/*
