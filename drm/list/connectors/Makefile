
CC = gcc
CFLAGS = -Wall -Wextra $(shell pkg-config --cflags libdrm)
LDLIBS = $(shell pkg-config --libs libdrm)

TARGET = drm_connectors
SOURCE = main.c

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean run
