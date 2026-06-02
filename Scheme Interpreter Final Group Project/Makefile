.PHONY: memtest clean

CC = clang
CFLAGS = -g

SRCS = linkedlist.c talloc_test.c talloc.c
HDRS = linkedlist.h value.h talloc.h
OBJS = $(SRCS:.c=.o)

TOKENIZER_SRCS = linkedlist.c talloc.c vector.c tokenizer.c main_tokenize.c
TOKENIZER_OBJS = $(TOKENIZER_SRCS:.c=.o)

PARSER_SRCS = linkedlist.c talloc.c tokenizer.c vector.c parser.c main_parse.c
PARSER_OBJS = $(PARSER_SRCS:.c=.o)

INTERPRETER_SRCS = linkedlist.c talloc.c tokenizer.c vector.c parser.c interpreter.c main.c
INTERPRETER_OBJS = $(INTERPRETER_SRCS:.c=.o)

linkedlist: $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

tokenizer: $(TOKENIZER_OBJS)
	$(CC) $(CFLAGS) $^ -o $@

parser: $(PARSER_OBJS)
	$(CC) $(CFLAGS) $^ -o $@

interpreter: $(INTERPRETER_OBJS)
	$(CC) $(CFLAGS) $^ -o $@

linkedlistmemtest: linkedlist
	valgrind --leak-check=full --show-leak-kinds=all ./$<

tokenizermemtest: tokenizer
	for i in 01 02 03 04 05 06 07 08 09 10 11 12 13 14; do \
		valgrind --leak-check=full --show-leak-kinds=all ./$< < test.tokenizer.input.$$i; \
	done

tokenizerdifftest: tokenizer
	for i in 01 02 03 04 05 06 07 08 09 10 11 12 13 14; do \
		./$< < test.tokenizer.input.$$i | diff - test.tokenizer.output.$$i; \
	done

parsermemtest: parser
	for i in 01 02 03 04; do \
		valgrind --leak-check=full --show-leak-kinds=all ./$< < test.parser.input.$$i; \
	done

parserdifftest: parser
	for i in 01 02 03 04; do \
		./$< < test.parser.input.$$i | diff - test.parser.output.$$i; \
	done

interpretermemtest: interpreter
	for i in 01 02 03 04 05 06 07 08 09 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31 32 33 34 35 36 37 38 39 40; do \
		valgrind --leak-check=full --show-leak-kinds=all ./$< < test.eval.input.$$i; \
	done

interpreterdifftest: interpreter
	for i in 01 02 03 04 05 06 07 08 09 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31 32 33 34 35 36 37 38 39 40; do \
		./$< < test.eval.input.$$i | diff - test.eval.output.$$i; \
	done

%.o : %.c $(HDRS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o
	rm -f linkedlist tokenizer parser interpreter
