###################################################################################################
#		 Makefile do programow : potokiFifo.c, producent.c, konsument.c			  #
###################################################################################################

.SUFFIXES: .c .cpp .o .x .h
SYSNAME = $(shell uname -s)
DIR = $(notdir $(CURDIR))

#==================================================================================================

# nazwy
MAIN_PROGRAM = potokiFifo
PRODUCENT = producent
KONSUMENT = konsument

# executable
EXEC_MAIN = $(MAIN_PROGRAM).x
EXEC_PRDC = $(PRODUCENT).x
EXEC_KONS = $(KONSUMENT).x


# object files
OBJC_MAIN = $(MAIN_PROGRAM).o
OBJC_PRDC = $(PRODUCENT).o
OBJC_KONS = $(KONSUMENT).o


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
all: $(EXEC_MAIN) $(EXEC_PRDC) $(EXEC_KONS)

$(EXEC_MAIN): $(OBJC_MAIN)
	$(LD) -o $@ $(LFLAGS) $^

$(EXEC_PRDC): $(OBJC_PRDC)
	$(LD) -o $@ $(LFLAGS) $^

$(EXEC_KONS): $(OBJC_KONS)
	$(LD) -o $@ $(LFLAGS) $^

# run (potokiFifo)
.PHONY: main
main: $(EXEC_MAIN) $(EXEC_PRDC) $(EXEC_KONS)
	./$(EXEC_MAIN) dane.txt kopia.txt ./$(EXEC_PRDC) ./$(EXEC_KONS)

# run (producent)
.PHONY: prdc
prdc: $(EXEC_PRDC)
	#./$(EXEC_PRDC) dane.txt kolejkaFifo
	xterm -hold -title PRODUCENT -e ./$(EXEC_PRDC) kolejkaFifo dane.txt &

# run (konsument)
.PHONY: kons
kons: $(EXEC_KONS)
	#./$(EXEC_KONS) kopia.txt kolejkaFifo
	xterm -hold -title KONSUMENT -e ./$(EXEC_KONS) kolejkaFifo kopia.txt 

.PHONY: fifo
fifo:
	mkfifo -m 644 kolejkaFifo

.PHONY: rmfifo
rmfifo:
	rm kolejkaFifo

# diff (roznica miedzy dane.txt a kopia.txt)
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

