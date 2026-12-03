#include "TaskSchedule.h"

#include <assert.h>


int
main()
{
	assert(TaskSchedule::IsValid("*/15 9-17 * * 1-5"));
	assert(TaskSchedule::IsValid("0,30 * * * *"));
	assert(TaskSchedule::IsValid("@daily"));
	assert(TaskSchedule::IsValid("@reboot"));
	assert(!TaskSchedule::IsValid("60 * * * *"));
	assert(!TaskSchedule::IsValid("* 24 * * *"));
	assert(!TaskSchedule::IsValid("* * 0 * *"));
	assert(!TaskSchedule::IsValid("* * * * monday"));
	assert(!TaskSchedule::IsValid("1, * * * *"));
	assert(!TaskSchedule::IsValid("*/0 * * * *"));
	assert(!TaskSchedule::IsValid("@sometimes"));

	assert(TaskSchedule::Matches("*/15 9-17 * * 1-5", 30, 10, 15, 10, 4));
	assert(!TaskSchedule::Matches("*/15 9-17 * * 1-5", 31, 10, 15, 10, 4));
	assert(!TaskSchedule::Matches("*/15 9-17 * * 1-5", 30, 18, 15, 10, 4));
	assert(!TaskSchedule::Matches("*/15 9-17 * * 1-5", 30, 10, 15, 10, 0));
	assert(TaskSchedule::Matches("0 0 15 * 1", 0, 0, 15, 10, 4));
	assert(TaskSchedule::Matches("0 0 15 * 1", 0, 0, 16, 10, 1));
	assert(TaskSchedule::Matches("0 0 * * 0", 0, 0, 18, 10, 0));
	assert(TaskSchedule::Matches("0 0 * * 7", 0, 0, 18, 10, 0));
	assert(TaskSchedule::Matches("@daily", 0, 0, 15, 10, 4));
	assert(!TaskSchedule::Matches("@daily", 1, 0, 15, 10, 4));
	assert(TaskSchedule::IsStartup("@reboot"));
	assert(!TaskSchedule::Matches("@reboot", 0, 0, 15, 10, 4));

	const char* quarterly = "@every:3m:2026-10-31T09:15";
	assert(TaskSchedule::IsValid(quarterly));
	assert(!TaskSchedule::Matches(quarterly, 15, 9, 31, 7, 5, 2026));
	assert(!TaskSchedule::Matches(quarterly, 14, 9, 31, 10, 6, 2026));
	assert(TaskSchedule::Matches(quarterly, 15, 9, 31, 10, 6, 2026));
	assert(TaskSchedule::Matches(quarterly, 15, 9, 31, 1, 0, 2027));
	assert(TaskSchedule::Matches(quarterly, 15, 9, 30, 4, 5, 2027));
	assert(TaskSchedule::Matches(quarterly, 15, 9, 31, 7, 6, 2027));
	assert(!TaskSchedule::Matches(quarterly, 15, 9, 31, 5, 1, 2027));
	const char* yearly = "@every:1y:2024-02-29T09:00";
	assert(TaskSchedule::Matches(yearly, 0, 9, 28, 2, 5, 2025));
	assert(!TaskSchedule::Matches(yearly, 0, 9, 28, 2, 1, 2028));
	assert(TaskSchedule::Matches(yearly, 0, 9, 29, 2, 2, 2028));
	assert(TaskSchedule::Matches("@every:45i:2026-12-31T23:30",
		15, 0, 1, 1, 5, 2027));
	assert(TaskSchedule::Matches("@every:5h:2026-12-31T23:30",
		30, 4, 1, 1, 5, 2027));
	assert(TaskSchedule::Matches("@every:2d:2024-02-28T09:00",
		0, 9, 1, 3, 5, 2024));
	assert(TaskSchedule::Matches("@every:2w:2026-12-24T09:00",
		0, 9, 7, 1, 4, 2027));
	assert(!TaskSchedule::IsValid("@every:0m:2026-10-31T09:15"));
	assert(!TaskSchedule::IsValid("@every:2147483648m:2026-10-31T09:15"));
	assert(!TaskSchedule::IsValid("@every:3m:2026-02-29T09:15"));
	assert(!TaskSchedule::IsValid("@every:3m:2026-10-31T24:15"));
	assert(!TaskSchedule::IsValid("@every:3x:2026-10-31T09:15"));
	assert(TaskSchedule::Matches("@monthly", 0, 0, 1, 1, 5, 2027));
	return 0;
}
//---------------------------------------------------------------------------------------------------------------------------------//
