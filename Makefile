CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = Kyle_testFC
OBJS = Kyle_testFC.o Kyle_libFC.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

Kyle_testFC.o: Kyle_testFC.c Kyle_libFC.h
	$(CC) $(CFLAGS) -c Kyle_testFC.c

Kyle_libFC.o: Kyle_libFC.c Kyle_libFC.h
	$(CC) $(CFLAGS) -c Kyle_libFC.c

clean:
	rm -f $(TARGET) $(OBJS) Kyle_Introduction.txt
