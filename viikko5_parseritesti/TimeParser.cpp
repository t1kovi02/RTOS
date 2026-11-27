#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "TimeParser.h"

// time format: HHMMSS (6 characters)
int time_parse(char *time) {

	// how many seconds, default returns error
	int seconds = TIME_LEN_ERROR;

	// TODO: Check that string is not null
	if (time == NULL || strlen(time) != 6) {
		return TIME_LEN_ERROR;
	}

	for (int i = 0; i < 6; i++) {
		if (!isdigit((unsigned char)time[i])) {
			return TIME_LEN_ERROR;
		}
	}

	// Parse values from time string
	// For example: 124033 -> 12hour 40min 33sec
	char hour_buf[3]   = { time[0], time[1], '\0' };
	char minute_buf[3] = { time[2], time[3], '\0' };
	char second_buf[3] = { time[4], time[5], '\0' };

	int values[3];
	values[0] = atoi(hour_buf);   // hour
	values[1] = atoi(minute_buf); // minute
	values[2] = atoi(second_buf); // second
	// Now you have:
	// values[0] hour
	// values[1] minute
	// values[2] second

	// TODO: Add boundary check time values: below zero or above limit not allowed
	// limits are 59 for minutes, 23 for hours, etc
	if (values[0] < 0 || values[0] > 23 ||
	    values[1] < 0 || values[1] > 59 ||
	    values[2] < 0 || values[2] > 59) {
		return TIME_VALUE_ERROR;
	}

	// TODO: Calculate return value from the parsed minutes and seconds
	// Otherwise error will be returned!
	// seconds = ...
	seconds = (values[1] * 60) + values[2];

	return seconds;
}