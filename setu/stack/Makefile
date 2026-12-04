CC = clang
CFLAGS = -Wall -Wextra -std=c11 -O2
LDFLAGS = -lm

TARGET = setu_calc
SRC = src/main.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) $(LDFLAGS) -o $(TARGET)

clean:
	rm -f $(TARGET)
