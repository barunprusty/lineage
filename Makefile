CC = gcc
CFLAGS = -Wall -Wextra -Iinclude
TARGET = lineage.exe
SRCS = $(wildcard src/*.c)

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	if exist $(TARGET) del /Q $(TARGET)
