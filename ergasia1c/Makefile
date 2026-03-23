CC = gcc
CFLAGS = -Wall -Wextra -g
DEBUG = 

ifeq ($(DEBUG), 1)
	CFLAGS += -DDEBUG
endif

SRCS = client.c operations.c
OBJS = $(SRCS:.c=.o)

EXEC = main

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CC) $(OBJS) -o $(EXEC)

# compile src files to object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(EXEC)

.PHONY: all clean

