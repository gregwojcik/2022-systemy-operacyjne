###################################################################################################
#				Makefile do programu : potoki.c					  #
###################################################################################################

.SUFFIXES: .c .cpp .o .x .h
SYSNAME = $(shell uname -s)
DIR = $(notdir $(CURDIR))

#==================================================================================================

# nazwy
PROGRAM = potoki

# executable
EXEC = $(PROGRAM).x

# object files
OBJC = $(PROGRAM).o

#--------------------------------------------------------------------------------------------------

# opcje kompilatora i linkera
CFLAGS = -Wall -std=c99 -pedantic -O -fPIC
LFLAGS = -Wall -std=c99 -pedantic -O

# kompilator i linker
CC = gcc
LD = $(CC)

#--------------------------------------------------------------------------------------------------

# reguly zaleznosci
%.o: %.c %.h
	$(CC) $(CFLAGS) -c $<
%.o: %.c
	$(CC) $(CFLAGS) -c $<

#==================================================================================================

# all
.PHONY: all
all: $(EXEC)

$(EXEC): $(OBJC)
	$(LD) -o $@ $(LFLAGS) $^

# run (potoki)
.PHONY: run
run: $(EXEC)
	./$(EXEC) dane.txt kopia.txt

# diff (roznica miedzy dane.txt a wynik.txt)
.PHONY: diff
diff: ./dane.txt ./kopia.txt
	diff -s ./dane.txt ./kopia.txt

# sprzatanie
.PHONY: clean tar
clean:
	rm -f *.o *~ *.a *.so *.x core core* a.out;

# archiwizacja
tar: clean
	(cd ../; tar -cvzf $(DIR).tar.gz  $(DIR) )

