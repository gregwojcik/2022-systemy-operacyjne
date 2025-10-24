###################################################################################################
#     Makefile do programow : procesy_a.c, procesy_b.c, procesy_c.c, procesy_d.c, procesy_e.c     #
###################################################################################################

.SUFFIXES: .c .cpp .o .x .h
SYSNAME = $(shell uname -s)
DIR = $(notdir $(CURDIR))

#==================================================================================================

# nazwy
NAME1 = procesy_a
NAME2 = procesy_b
NAME3 = procesy_c
NAME4 = procesy_d
NAME5 = procesy_e

# executable
EXEC1 = $(NAME1).x
EXEC2 = $(NAME2).x
EXEC3 = $(NAME3).x
EXEC4 = $(NAME4).x
EXEC5 = $(NAME5).x


# object files
OBJS1 = $(NAME1).o
OBJS2 = $(NAME2).o
OBJS3 = $(NAME3).o
OBJS4 = $(NAME4).o
OBJS5 = $(NAME5).o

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
all: $(EXEC1) $(EXEC2) $(EXEC3)

$(EXEC1): $(OBJS1)
	$(LD) -o $@ $(LFLAGS) $^

$(EXEC2): $(OBJS2)
	$(LD) -o $@ $(LFLAGS) $^

$(EXEC3): $(OBJS3)
	$(LD) -o $@ $(LFLAGS) $^

$(EXEC4): $(OBJS4)
	$(LD) -o $@ $(LFLAGS) $^

$(EXEC5): $(OBJS5)
	$(LD) -o $@ $(LFLAGS) $^

# run1 (procesy_a)
.PHONY: run1
run1: $(EXEC1)
	./$(EXEC1)
# run2 (procesy_b)
.PHONY: run2
run2: $(EXEC2)
	./$(EXEC2)

# run3 (procesy_c)
.PHONY: run3
run3: $(EXEC3)
	./$(EXEC3)

# run4 (procesy_d)
.PHONY: run4
run4: $(EXEC4)
	./$(EXEC4)

# run5 (procesy_e)
.PHONY: run5
run5: $(EXEC5)
	./$(EXEC5)

# sprzatanie
.PHONY: clean tar
clean:
	rm -f *.o *~ *.a *.so *.x core core* a.out;
	rm -rf ${LIB_DIR}

# archiwizacja
tar: clean
	(cd ../; tar -cvzf $(DIR).tar.gz  $(DIR) )
