CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = analyzer

all: $(TARGET)

$(TARGET): main.o record.o
$(CC) $(CFLAGS) -o $(TARGET) main.o record.o

main.o: main.c record.h
$(CC) $(CFLAGS) -c main.c

record.o: record.c record.h
$(CC) $(CFLAGS) -c record.c

clean:
del /Q *.o $(TARGET).exe cleaned_data.txt 2>nul
