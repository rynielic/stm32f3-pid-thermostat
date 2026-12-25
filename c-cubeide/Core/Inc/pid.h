#ifndef PID_H
#define PID_H

#include <stdbool.h>

struct Pid {
	float kp;
	float ki;
	float kd;
	float setpoint;
	float previous_error;
	float integral;
	bool has_prev;
};

struct Pid pid_new(float kp, float ki, float kd, float setpoint);

float pid_output(struct Pid *pid, float current_temperature, float dt);

#endif
