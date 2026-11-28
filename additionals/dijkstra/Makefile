
CC=clang
CFLAGS=-Wall -Wextra -Iinclude

OBJDIR=./build

all: create_objdir $(OBJDIR)/graph

$(OBJDIR)/graph: $(OBJDIR)/main.o $(OBJDIR)/graph.o $(OBJDIR)/parse.o
	$(CC) $(CFLAGS) $^ -o $@


$(OBJDIR)/%.o: src/%.c include/*.h
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: create_objdir

create_objdir:
	mkdir -p $(OBJDIR)
