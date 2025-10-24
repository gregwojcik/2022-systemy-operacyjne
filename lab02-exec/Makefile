###################################################################################################
#		     Makefile do programow : procesy_exec.c , procesy_print.c			  #
###################################################################################################

.SUFFIXES: .c .cpp .o .x .h
SYSNAME = $(shell uname -s)
DIR = $(notdir $(CURDIR))

#==================================================================================================

# nazwy
PROGRAM1 = procesy_exec
PROGRAM2 = procesy_print

# executable
EXEC1 = $(PROGRAM1).x
EXEC2 = $(PROGRAM2).x

# object files
OBJC1 = $(PROGRAM1).o
OBJC2 = $(PROGRAM2).o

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
# cel: prerekwizyty

# all
.PHONY: all
all: $(EXEC1) $(EXEC2)

$(EXEC1): $(OBJC1)
	$(LD) -o $@ $(LFLAGS) $^
$(EXEC2): $(OBJC2)
	$(LD) -o $@ $(LFLAGS) $^

# run1 (procesy_exec)
.PHONY: run
run: $(EXEC1) $(EXEC2)
	./$(EXEC1) $(EXEC2)

# sprzatanie
.PHONY: clean tar
clean:
	rm -f *.o *~ *.a *.so *.x core core* a.out;

# archiwizacja
tar: clean
	(cd ../; tar -cvzf $(DIR).tar.gz  $(DIR) )
