ifeq ($(origin CC),default)
CC := gcc
endif
CFLAGS ?= -std=gnu11 -O2 -Wall -Wextra -Werror -fsanitize=address,undefined
CPPFLAGS := -I../airoha-xpon/src
TARGET := test_xpon_proto

.PHONY: all test clean

all: $(TARGET)

$(TARGET): test_xpon_proto.c ../airoha-xpon/src/airoha-xpon-proto.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $<

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
