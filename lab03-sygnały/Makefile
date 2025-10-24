###################################################################################################
#	  Makefile do programow : sygnaly_a.c , sygnaly_b.c , sygnaly_c.c, sygnaly_mid.c	  #
###################################################################################################

.SUFFIXES: .c .cpp .o .x .h
SYSNAME = $(shell uname -s)
DIR = $(notdir $(CURDIR))

#==================================================================================================

# nazwy
PROGRAM1 = sygnaly_a
PROGRAM2 = sygnaly_b
PROGRAM3 = sygnaly_c
PROGRAM4 = sygnaly_mid

# executable
EXEC1 = $(PROGRAM1).x
EXEC2 = $(PROGRAM2).x
EXEC3 = $(PROGRAM3).x
EXEC4 = $(PROGRAM4).x

# object files
OBJC1 = $(PROGRAM1).o
OBJC2 = $(PROGRAM2).o
OBJC3 = $(PROGRAM3).o
OBJC4 = $(PROGRAM4).o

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
all: $(EXEC1) $(EXEC2) $(EXEC3) $(EXEC4)

$(EXEC1): $(OBJC1)
	$(LD) -o $@ $(LFLAGS) $^
$(EXEC2): $(OBJC2)
	$(LD) -o $@ $(LFLAGS) $^
$(EXEC3): $(OBJC3)
	$(LD) -o $@ $(LFLAGS) $^
$(EXEC4): $(OBJC4)
	$(LD) -o $@ $(LFLAGS) $^

# run1 (procesy_a)
.PHONY: run1
run1: $(EXEC1)
	./$(EXEC1) w 2

# run2 (procesy_b)
.PHONY: run2
run2: $(EXEC2) $(EXEC1)
	./$(EXEC2) $(EXEC1) w 14

# run3 (procesy_c)
.PHONY: run3
run3: $(EXEC3) $(EXEC4) $(EXEC1)
	./$(EXEC3) $(EXEC4) $(EXEC1) 3 w 2


# sprzatanie
.PHONY: clean tar
clean:
	rm -f *.o *~ *.a *.so *.x core core* a.out;

# archiwizacja
tar: clean
	(cd ../; tar -cvzf $(DIR).tar.gz  $(DIR) )

