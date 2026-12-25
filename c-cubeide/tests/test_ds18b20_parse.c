#include "unity.h"
#include "ds18b20_parse.h"
#include "crc8.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

void setUp(void) {}
void tearDown(void) {}

void test_centi_to_c_conversion(void)
{
	int32_t neg_centi_c = -2500;
	int32_t pos_centi_c = 2500;
	int32_t float_centi_c = 2506;
	TEST_ASSERT_FLOAT_WITHIN(0.01f, -25.0f, ds18b20_centi_to_c(neg_centi_c));
	TEST_ASSERT_FLOAT_WITHIN(0.01f, 25.0f, ds18b20_centi_to_c(pos_centi_c));
	TEST_ASSERT_FLOAT_WITHIN(0.01f, 25.06f, ds18b20_centi_to_c(float_centi_c));
}

void test_positive_valid_frame(void)
{
	uint8_t buf[9] = {0x91, 0x01, 0x7F, 0x80, 0x7F, 0xFF, 0x0F, 0x10, 0xAA};
	int32_t centi_c;

	TEST_ASSERT_EQUAL_INT(DS18B20_OK, ds18b20_parse(buf, sizeof buf, &centi_c));
	TEST_ASSERT_EQUAL_INT(2506, centi_c);
}

void test_negative_valid_frame(void)
{
	uint8_t scratchpad1[9] = {0xF8, 0xFF, 0x7F, 0x80, 0x7F, 0xFF, 0x0F, 0x10, 0x00};
	scratchpad1[8] = crc8(scratchpad1, 8);
	int32_t centi_c1;

	uint8_t scratchpad2[9] = {0x90, 0xFC, 0x7F, 0x80, 0x7F, 0xFF, 0x0F, 0x10, 0x00};
	scratchpad2[8] = crc8(scratchpad2, 8);
	int32_t centi_c2;

	TEST_ASSERT_EQUAL_INT(DS18B20_OK, ds18b20_parse(scratchpad1, sizeof scratchpad1, &centi_c1));
	TEST_ASSERT_EQUAL_INT(DS18B20_OK, ds18b20_parse(scratchpad2, sizeof scratchpad2, &centi_c2));
	TEST_ASSERT_EQUAL_INT(-50, centi_c1);
	TEST_ASSERT_EQUAL_INT(-5500, centi_c2);
}

void test_range_limits(void)
{
	uint8_t scratchpad1[9] = {0xD0, 0x07, 0x7F, 0x80, 0x7F, 0xFF, 0x0F, 0x10, 0x00};
	scratchpad1[8] = crc8(scratchpad1, 8);
	int32_t centi_c1;

	uint8_t scratchpad2[9] = {0xD1, 0x07, 0x7F, 0x80, 0x7F, 0xFF, 0x0F, 0x10, 0x00};
	scratchpad2[8] = crc8(scratchpad2, 8);
	int32_t centi_c2;

	uint8_t scratchpad3[9] = {0x8F, 0xFC, 0x7F, 0x80, 0x7F, 0xFF, 0x0F, 0x10, 0x00};
	scratchpad3[8] = crc8(scratchpad3, 8);
	int32_t centi_c3;

	TEST_ASSERT_EQUAL_INT(DS18B20_OK, ds18b20_parse(scratchpad1, sizeof scratchpad1, &centi_c1));
	TEST_ASSERT_EQUAL_INT(DS18B20_ERR_TEMP_OUTSIDE_RANGE, ds18b20_parse(scratchpad2, sizeof scratchpad2, &centi_c2));
	TEST_ASSERT_EQUAL_INT(DS18B20_ERR_TEMP_OUTSIDE_RANGE, ds18b20_parse(scratchpad3, sizeof scratchpad3, &centi_c3));
}

void test_pass_null_buf(void) {
	uint8_t *buf = NULL;
	int32_t centi_c;

	TEST_ASSERT_TRUE(ds18b20_parse(buf, 9, &centi_c) == DS18B20_ERR_NULL);
}

void test_pass_null_centi_c(void) {
	uint8_t buf[9] = {0x91, 0x01, 0x7F, 0x80, 0x7F, 0xFF, 0x0F, 0x10, 0xAA};

	TEST_ASSERT_TRUE(ds18b20_parse(buf, 9, NULL) == DS18B20_ERR_NULL);
}

void test_pass_wrong_len(void) {
	uint8_t buf[9] = {0x91, 0x01, 0x7F, 0x80, 0x7F, 0xFF, 0x0F, 0x10, 0xAA};
	int32_t centi_c;

	TEST_ASSERT_TRUE(ds18b20_parse(buf, 8, &centi_c) == DS18B20_ERR_BAD_SCRATCHPAD);
	TEST_ASSERT_TRUE(ds18b20_parse(buf, 0, &centi_c) == DS18B20_ERR_BAD_SCRATCHPAD);
}

void test_pass_bad_scratchpad(void) {
	uint8_t buf[9] = {0x91, 0x01, 0x7F, 0x80, 0x7F, 0xFF, 0x0F, 0x10, 0xAA};
	int32_t centi_c;

	TEST_ASSERT_TRUE(ds18b20_parse(buf, 10, &centi_c) == DS18B20_ERR_BAD_SCRATCHPAD);
}

void test_pass_all_zeros(void) {
	uint8_t buf[9] = {0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U};
	int32_t centi_c;

	TEST_ASSERT_TRUE(ds18b20_parse(buf, sizeof buf, &centi_c) == DS18B20_ERR_BUS_STUCK_LOW);
}

void test_pass_all_ffs(void) {
	uint8_t buf[9] = {0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU};
	int32_t centi_c;

	TEST_ASSERT_TRUE(ds18b20_parse(buf, sizeof buf, &centi_c) == DS18B20_ERR_BUS_OPEN);
}

void test_flip_bit(void)
{
	uint8_t buf[9] = {0x91, 0x01, 0x7F, 0x80, 0x7F, 0xFF, 0x0F, 0x10, 0xAA};
	int32_t centi_c;

	// flip
	buf[2] = (uint8_t)(buf[2] ^ (1U << 7));

	TEST_ASSERT_TRUE(ds18b20_parse(buf, sizeof buf, &centi_c) == DS18B20_ERR_CRC);
}

void test_bad_fourth_byte_mask(void)
{
	uint8_t buf[9] = {0x91, 0x01, 0x7F, 0x80, 0x1A, 0xFF, 0x0F, 0x10, 0xAA};
	buf[8] = crc8(buf, 8);
	int32_t centi_c;

	TEST_ASSERT_TRUE(ds18b20_parse(buf, sizeof buf, &centi_c) == DS18B20_ERR_BAD_SCRATCHPAD);
}

void test_crc_err_fifth_byte_flip(void)
{
	uint8_t buf[9] = {0x91, 0x01, 0x7F, 0x80, 0x7F, 0xFA, 0x0F, 0x10, 0xAA};
	int32_t centi_c;

	TEST_ASSERT_TRUE(ds18b20_parse(buf, sizeof buf, &centi_c) == DS18B20_ERR_CRC);
}

void test_bad_fifth_byte_mask(void)
{
	uint8_t buf[9] = {0x91, 0x01, 0x7F, 0x80, 0x7F, 0xFA, 0x0F, 0x10, 0xAA};
	buf[8] = crc8(buf, 8);
	int32_t centi_c;

	TEST_ASSERT_TRUE(ds18b20_parse(buf, sizeof buf, &centi_c) == DS18B20_ERR_BAD_SCRATCHPAD);
}

void test_bad_seventh_byte_mask(void)
{
	uint8_t buf[9] = {0x91, 0x01, 0x7F, 0x80, 0x7F, 0xFF, 0x0F, 0xA0, 0xAA};
	buf[8] = crc8(buf, 8);
	int32_t centi_c;

	TEST_ASSERT_TRUE(ds18b20_parse(buf, sizeof buf, &centi_c) == DS18B20_ERR_BAD_SCRATCHPAD);
}

void test_out_stays_unchanged_after_error(void)
{
	// Wrong seventh bit
	uint8_t buf[9] = {0x91, 0x01, 0x7F, 0x80, 0x7F, 0xFF, 0x0F, 0xA0, 0xAA};
	buf[8] = crc8(buf, 8);
	int32_t centi_c = 12345;

	TEST_ASSERT_TRUE(ds18b20_parse(buf, sizeof buf, &centi_c) == DS18B20_ERR_BAD_SCRATCHPAD);
	TEST_ASSERT_EQUAL_INT(12345, centi_c);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_centi_to_c_conversion);
    RUN_TEST(test_positive_valid_frame);
    RUN_TEST(test_negative_valid_frame);
    RUN_TEST(test_range_limits);
	RUN_TEST(test_pass_null_buf);
	RUN_TEST(test_pass_null_centi_c);
	RUN_TEST(test_pass_wrong_len);
	RUN_TEST(test_pass_bad_scratchpad);
	RUN_TEST(test_pass_all_zeros);
    RUN_TEST(test_pass_all_ffs);
	RUN_TEST(test_flip_bit);
	RUN_TEST(test_bad_fourth_byte_mask);
	RUN_TEST(test_bad_fifth_byte_mask);
	RUN_TEST(test_crc_err_fifth_byte_flip);
	RUN_TEST(test_bad_seventh_byte_mask);
	RUN_TEST(test_out_stays_unchanged_after_error);

    return UNITY_END();
}
