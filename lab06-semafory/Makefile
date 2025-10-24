###################################################################################################
#						Makefile do programow : semafory.c, wykluczanie.c						  #
#						i bibliotek : SemLib.h SemLib										      #
###################################################################################################

.SUFFIXES: .c .cpp .o .x .h
SYSNAME = $(shell uname -s)
DIR = $(notdir $(CURDIR))

#==================================================================================================

# kompilator i linker
CC = gcc
LD = $(CC)

CFLAGS = -Wall -std=c99 -pedantic -O -fPIC
LFLAGS = -Wall -std=c99 -pedantic -O

LDLIBS = -lm

# reguly zaleznosci
%.o: %.c %.h
	$(CC) $(CFLAGS) -c $<
%.o: %.c
	$(CC) $(CFLAGS) -c $<

#--------------------------------------------------------------------------------------------------

# nazwy
MAIN_PROGRAM = semafory
WYKLUCZANIE = wykluczanie
LIBRARY = SemLib

ILE_WYWOLAN = 6
ILE_SEKCJI = 3

# executable
EXEC_MAIN = $(MAIN_PROGRAM).x
EXEC_WYKLUCZANIE = $(WYKLUCZANIE).x

# object files
OBJC_MAIN = $(MAIN_PROGRAM).o
OBJC_WYKLUCZANIE = $(WYKLUCZANIE).o

#--------------------------------------------------------------------------------------------------

# biblioteka statyczna
LIB_NAME = WlasneFunkcje
LIB_DIR = ./lib
LIB_STAT = lib$(LIB_NAME).a
OBJC_LIB = $(LIBRARY).o
HEADER = $(LIBRARY).h

# opcje archiwizera
AR = ar
ARFLAGS = rsv

# tworzenie biblioteki statycznej przy pomocy programu archiwizujacego
$(LIB_STAT): $(OBJC_LIB)
	$(AR) $(ARFLAGS) $@ $?
	mkdir -p $(LIB_DIR)
	mv $(LIB_STAT) $(LIB_DIR)

# reg. zaleznosci dla programow z biblioteka statyczna
$(EXEC_MAIN): $(OBJC_MAIN) $(LIB_STAT)
	#rm -f $(LIB_DIR)
	$(LD) -o $@ $(LFLAGS) $(OBJC_MAIN) -L$(LIB_DIR) -l$(LIB_NAME) $(LDLIBS)

$(EXEC_WYKLUCZANIE): $(OBJC_WYKLUCZANIE) $(LIB_STAT)
	#rm -f $(LIB_DIR)
	$(LD) -o $@ $(LFLAGS) $(OBJC_WYKLUCZANIE) -L$(LIB_DIR) -l$(LIB_NAME) $(LDLIBS)

$(OBJC_MAIN): $(HEADER)
$(OBJC_WYKLUCZANIE): $(HEADER)


#==================================================================================================

# run (semafory)
.PHONY: main
main: SemLib.h SemLib.c $(EXEC_MAIN) $(EXEC_WYKLUCZANIE)
	rm -f numer.txt
	./$(EXEC_MAIN) $(EXEC_WYKLUCZANIE) $(ILE_WYWOLAN) $(ILE_SEKCJI)

# sprzatanie
.PHONY: clean tar
clean:
	rm -f *.o *~ *.a *.so *.x core core* a.out;

# archiwizacja
tar: clean
	(cd ../; tar -cvzf $(DIR).tar.gz  $(DIR) )



