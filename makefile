CC = gcc
CFLAGS = -g -O2 -Wall -Wextra -Werror -std=c17 -Wdiscarded-qualifiers -Wincompatible-pointer-types -Wint-conversion -pedantic

SRCDIR = src
OBJDIR = obj
BINDIR = bin

APP = $(BINDIR)/app

.PHONY: all run clean

all: $(APP)

$(APP): $(OBJDIR)/main.o $(OBJDIR)/vector.o | $(BINDIR)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJDIR)/%.o: $(SRCDIR)/%.c $(SRCDIR)/vector.h | $(OBJDIR)
	$(CC) $(CFLAGS) -I$(SRCDIR) -c -o $@ $<

$(OBJDIR) $(BINDIR):
	mkdir -p $@

run: $(APP)
	./$(APP)

clean:
	$(RM) -r $(OBJDIR) $(BINDIR)
