#include "unity.h"
#include "pid.h"

#include <stdbool.h>
#include <stddef.h>
#include <math.h>

void setUp(void) {}
void tearDown(void) {}

void pass_null_sets_zero_output(void)
{
	struct Pid *pid = NULL;
	TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, pid_output(pid, 30.0f, 1.0f));
}

void prev_error_stores_on_early_return(void)
{
	struct Pid pid = pid_new(1.0f, 2.0f, 3.0f, 55.0f);
	TEST_ASSERT_FLOAT_WITHIN(0.01f, 100.0f, pid_output(&pid, 30.0f, 1.0f));
	TEST_ASSERT_TRUE(pid.has_prev);
	TEST_ASSERT_FLOAT_WITHIN(0.01f, 25.0f, pid.previous_error);
}

void prev_error_stores_correctly(void)
{
	struct Pid pid = pid_new(1.0f, 2.0f, 3.0f, 55.0f);
	// first cycle banging
	TEST_ASSERT_FLOAT_WITHIN(0.01f, 100.0f, pid_output(&pid, 30.0f, 1.0f));
	TEST_ASSERT_FLOAT_WITHIN(0.01f, 25.0f, pid.previous_error);
	// second cycle banging
	TEST_ASSERT_FLOAT_WITHIN(0.01f, 100.0f, pid_output(&pid, 35.0f, 1.0f));
	TEST_ASSERT_FLOAT_WITHIN(0.01f, 20.0f, pid.previous_error);

	struct Pid pid1 = pid_new(1.0f, 2.0f, 3.0f, 55.0f);
	// first cycle normal path
	pid_output(&pid1, 53.0f, 1.0f);
	TEST_ASSERT_FLOAT_WITHIN(0.01f, 2.0f, pid1.previous_error);
	// second cycle normal path
	pid_output(&pid1, 54.0f, 1.0f);
	TEST_ASSERT_FLOAT_WITHIN(0.01f, 1.0f, pid1.previous_error);
}

void output_clamping(void)
{
	struct Pid pid = pid_new(1.0f, 2.0f, 3.0f, 55.0f);
	TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, pid_output(&pid, 56.0f, 1.0f));

	struct Pid pid2 = pid_new(90.0f, 0.0f, 0.0f, 55.0f);
	TEST_ASSERT_FLOAT_WITHIN(0.01f, 100.0f, pid_output(&pid2, 52.0f, 1.0f));
}

void first_step_has_no_derivative_spike(void)
{
	struct Pid pid = pid_new(1.0f, 2.0f, 3.0f, 55.0f);
	// pid.has_prev = false
	float out = pid_output(&pid, 52.0f, 1.0f);
	TEST_ASSERT_FLOAT_WITHIN(0.01f, 9.0f, out);
}

void derivative_term_stores_correctly(void)
{
	struct Pid pid = pid_new(1.0f, 0.0f, 1.0f, 55.0f);
	// pid.has_prev = false
	float out = pid_output(&pid, 53.0f, 0.5f);
	TEST_ASSERT_FLOAT_WITHIN(0.01f, 2.0f, out);
	out = pid_output(&pid, 51.0f, 0.5f);
	TEST_ASSERT_FLOAT_WITHIN(0.01f, 8.0f, out);
}

void pid_new_sets_zeros_correctly(void)
{
    struct Pid pid = pid_new(1.0f, 2.0f, 3.0f, 40.0f);

    TEST_ASSERT_FALSE(pid.has_prev);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, pid.previous_error);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, pid.integral);
}

void integral_regression_test(void)
{
    struct Pid pid = pid_new(1.0f, 2.0f, 3.0f, 40.0f);
    float integral0 = pid.integral;

    pid_output(&pid, 36.0f, 1.0f);
    float integral1 = pid.integral;

    pid_output(&pid, 38.0f, 1.0f);
    float integral2 = pid.integral;

    TEST_ASSERT_TRUE(integral0 < integral1);
    TEST_ASSERT_TRUE(integral1 < integral2);
}

void integral_saturation(void)
{
    struct Pid pid1 = pid_new(1.0f, 2.0f, 3.0f, 25.0f);
    pid_output(&pid1, 23.0f, 100.0f);
    pid_output(&pid1, 24.0f, 100.0f);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 50.0f, pid1.integral);

    struct Pid pid2 = pid_new(1.0f, 2.0f, 3.0f, 25.0f);
    pid_output(&pid2, 23.0f, 100.0f);
    pid_output(&pid2, 27.0f, 100.0f);
    TEST_ASSERT_FLOAT_WITHIN(0.01f,-50.0f, pid2.integral);
}

void pass_only_kp(void)
{
    struct Pid pid = pid_new(1.0f, 0.0f, 0.0f, 40.0f);

    TEST_ASSERT_FLOAT_WITHIN(0.01f, 2.0f, pid_output(&pid, 38.0f, 1.0f));
}

void bang_bang_threshold_clamps_correctly(void)
{
    struct Pid pid = pid_new(10.0f, 0.0f, 1.0f, 60.0f);

    TEST_ASSERT_FLOAT_WITHIN(0.01f, 100.0f, pid_output(&pid, 50.0f, 1.0f));
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 12.0f, pid_output(&pid, 58.0f, 1.0f));
}

void dt_does_not_crash(void)
{
    struct Pid pid = pid_new(1.0f, 2.0f, 3.0f, 60.0f);
    struct Pid pid1 = pid_new(1.0f, 0.0f, 10.0f, 60.0f);
    struct Pid pid2 = pid_new(1.0f, 0.0f, 10.0f, 60.0f);

    TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, pid_output(&pid, 50.0f, 0.0f));
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, pid_output(&pid1, 58.0f, -1.0f));
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, pid_output(&pid2, 58.0f, NAN));
    TEST_ASSERT_FALSE(pid.has_prev);
    TEST_ASSERT_FALSE(pid1.has_prev);
    TEST_ASSERT_FALSE(pid2.has_prev);
}

int main(void)
{
    UNITY_BEGIN();

    // crash
    RUN_TEST(pass_null_sets_zero_output);
    RUN_TEST(dt_does_not_crash);

    // prev_error
    RUN_TEST(prev_error_stores_on_early_return);
    RUN_TEST(prev_error_stores_correctly);

    // pid terms
    RUN_TEST(integral_regression_test);
    RUN_TEST(integral_saturation);
    RUN_TEST(first_step_has_no_derivative_spike);
    RUN_TEST(derivative_term_stores_correctly);

    // pid init
    RUN_TEST(pid_new_sets_zeros_correctly);
    RUN_TEST(pass_only_kp);

    // clamping
    RUN_TEST(output_clamping);
    RUN_TEST(bang_bang_threshold_clamps_correctly);

    return UNITY_END();
}
