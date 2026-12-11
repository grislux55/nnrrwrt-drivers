ifndef CC
CC := gcc
endif
CFLAGS ?= -std=gnu11 -O2 -Wall -Wextra -Werror -fsanitize=address,undefined
CPPFLAGS := -I../airoha-xpon/src
TARGETS := test_xpon_proto test_xpon_compat_618 test_xpon_compat_619 test_xpon_compat_73 test_xpon_compat_74

.PHONY: all test clean

all: $(TARGETS)

test_xpon_proto: test_xpon_proto.c ../airoha-xpon/src/airoha-xpon-proto.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $<

test_xpon_compat_618: test_xpon_compat.c ../airoha-pon-frontends/src/airoha-pon-compat.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -DTEST_LINUX_MAJOR=6 -DTEST_LINUX_MINOR=18 -o $@ $<

test_xpon_compat_619: test_xpon_compat.c ../airoha-pon-frontends/src/airoha-pon-compat.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -DTEST_LINUX_MAJOR=6 -DTEST_LINUX_MINOR=19 -o $@ $<

test_xpon_compat_73: test_xpon_compat.c ../airoha-pon-frontends/src/airoha-pon-compat.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -DTEST_LINUX_MAJOR=7 -DTEST_LINUX_MINOR=3 -o $@ $<

test_xpon_compat_74: test_xpon_compat.c ../airoha-pon-frontends/src/airoha-pon-compat.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -DTEST_LINUX_MAJOR=7 -DTEST_LINUX_MINOR=4 -o $@ $<

test: $(TARGETS)
	./test_xpon_proto
	./test_xpon_compat_618
	./test_xpon_compat_619
	./test_xpon_compat_73
	./test_xpon_compat_74

clean:
	rm -f $(TARGETS) test_xpon_compat
