CC = mpicc
CFLAGS = -std=c99 -Wall -Wextra -O2
TARGET = main

all: \$(TARGET)

\$(TARGET): main.c
	\$(CC) \$(CFLAGS) -o \$(TARGET) main.c

clean:
	rm -f \$(TARGET) *.o
EOT