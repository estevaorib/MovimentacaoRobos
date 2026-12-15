# make                       compila o binario ./corredor
# make exeRobos [N=32]       roda com valgrind (regra exigida no enunciado)
# make helgrind              procura condicoes de corrida com o helgrind
# make tsan                  compila com ThreadSanitizer e roda com 64 robos
# make clean                 apaga os binarios

CC      = gcc
override CFLAGS += -Wall -Wextra -g -pthread
LDFLAGS = -pthread

BIN     = corredor
SRCS    = main.c utils.c robo.c corredor.c registro.c
HDRS    = common.h robo.h corredor.h registro.h

N       ?= 32

.PHONY: all clean exeRobos helgrind tsan

all: $(BIN)

$(BIN): $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) -o $@ $(SRCS) $(LDFLAGS)

exeRobos: $(BIN)
	valgrind --leak-check=full ./$(BIN) $(N)

helgrind: $(BIN)
	valgrind --tool=helgrind ./$(BIN) 16

$(BIN)_tsan: $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) -O1 -fsanitize=thread -o $@ $(SRCS) $(LDFLAGS) -fsanitize=thread

tsan: $(BIN)_tsan
	./$(BIN)_tsan 64

clean:
	rm -f $(BIN) $(BIN)_tsan *.o
