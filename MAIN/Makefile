CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -O2
TARGET  = sorts

SRCS    = main.c data.c report.c sort_1.c sort_2.c sort_3.c
OBJS    = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

main.o:   main.c common.h data.h report.h sort_1.h sort_2.h sort_3.h
data.o:   data.c data.h common.h
report.o: report.c report.h data.h common.h
sort_1.o: sort_1.c sort_1.h common.h
sort_2.o: sort_2.c sort_2.h common.h
sort_3.o: sort_3.c sort_3.h common.h

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe data.txt 

.PHONY: all run clean