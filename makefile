CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -pedantic -g

TARGET = example_usage
TEST_TARGET = test_event_reporter
LIB = event_reporter.o

SOURCES = event_reporter.c example_usage.c test_event_reporter.c
HEADERS = event_reporter.h

OBJECTS = event_reporter.o example_usage.o
TEST_OBJECTS = event_reporter.o test_event_reporter.o

$(TARGET): event_reporter.o example_usage.o
	$(CC) -o $@ $^

$(TEST_TARGET): event_reporter.o test_event_reporter.o
	$(CC) -o $@ $^

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c -o $@ $<

clean_all_but_logfiles:
	rm -f *.o $(TARGET) $(TEST_TARGET)

clean: $(MAKE) clean_all_but_logfiles
	rm -f *.o workflow_events.log test_*.log

run: $(TARGET)
	./$(TARGET)
	$(MAKE) clean_all_but_logfiles

test: $(TEST_TARGET)
	./$(TEST_TARGET)
	$(MAKE) clean

.PHONY: all run test clean
