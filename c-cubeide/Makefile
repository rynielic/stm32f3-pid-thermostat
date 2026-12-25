.PHONY: test clean

CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Werror -Wsign-compare -ICore/Inc -Itests/unity

test: test_pid test_crc8 test_ds18b20_parse
	./test_pid
	./test_crc8
	./test_ds18b20_parse

clean:
	rm -f test_pid test_crc8 test_ds18b20_parse

test_pid: tests/test_pid.c Core/Src/pid.c Core/Inc/pid.h tests/unity/unity.c
	$(CC) $(CFLAGS) tests/test_pid.c Core/Src/pid.c tests/unity/unity.c -o $@

test_crc8: tests/test_crc8.c Core/Src/crc8.c Core/Inc/crc8.h tests/unity/unity.c
	$(CC) $(CFLAGS) tests/test_crc8.c Core/Src/crc8.c tests/unity/unity.c -o $@

test_ds18b20_parse: tests/test_ds18b20_parse.c Core/Src/ds18b20_parse.c Core/Src/crc8.c Core/Inc/ds18b20_parse.h Core/Inc/crc8.h tests/unity/unity.c
	$(CC) $(CFLAGS) tests/test_ds18b20_parse.c Core/Src/ds18b20_parse.c Core/Src/crc8.c tests/unity/unity.c -o $@