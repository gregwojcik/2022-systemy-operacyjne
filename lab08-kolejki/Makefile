###################################################################################################
#						Makefile do programow : klient.c, serwer.c								  #
#						i bibliotek : kolejki_library.c, kolejki_library.h					      #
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
KLIENT = klient
SERWER = serwer
LIBRARY = kolejki_library

# executable
EXEC_KLIENT = $(KLIENT).x
EXEC_SERWER = $(SERWER).x

# object files
OBJC_KLIENT = $(KLIENT).o
OBJC_SERWER = $(SERWER).o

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
$(EXEC_KLIENT): $(OBJC_KLIENT) $(LIB_STAT)
	#rm -f $(LIB_DIR)
	$(LD) -o $@ $(LFLAGS) $(OBJC_KLIENT) -L$(LIB_DIR) -l$(LIB_NAME) $(LDLIBS)

$(EXEC_SERWER): $(OBJC_SERWER) $(LIB_STAT)
	#rm -f $(LIB_DIR)
	$(LD) -o $@ $(LFLAGS) $(OBJC_SERWER) -L$(LIB_DIR) -l$(LIB_NAME) $(LDLIBS)

$(OBJC_KLIENT): $(HEADER)
$(OBJC_SERWER): $(HEADER)


#==================================================================================================

# run (klient)
.PHONY: klient
klient: $(LIBRARY).h $(LIBRARY).c $(EXEC_KLIENT)
	./$(EXEC_KLIENT)

.PHONY: xk1
xk1: $(LIBRARY).h $(LIBRARY).c $(EXEC_KLIENT)
	xterm -hold -title KLIENT1 -bg DarkGreen -e ./klient.x &

.PHONY: xk2
xk2: $(LIBRARY).h $(LIBRARY).c $(EXEC_KLIENT)
	xterm -hold -title KLIENT2 -bg DarkGreen -e ./klient.x &

.PHONY: xk3
xk3: $(LIBRARY).h $(LIBRARY).c $(EXEC_KLIENT)
	xterm -hold -title KLIENT3 -bg DarkGreen -e ./klient.x &


# run (serwer)
.PHONY: serwer
serwer: $(LIBRARY).h $(LIBRARY).c $(EXEC_SERWER)
	./$(EXEC_SERWER)

.PHONY: xs
xs: $(LIBRARY).h $(LIBRARY).c $(EXEC_SERWER)
	xterm -hold -title SERWER -bg DarkRed -e ./serwer.x &


# sprzatanie
.PHONY: clean tar
clean:
	rm -f *.o *~ *.a *.so *.x core core* a.out;


# archiwizacja
tar: clean
	(cd ../; tar -cvzf $(DIR).tar.gz  $(DIR) )


