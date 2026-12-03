#include "TaskModel.h"

#include <assert.h>


int
main()
{
	TaskModel model;
	model.Load("# keep this comment\nPATH=/boot/system/bin\n"
		"15 9 * * 1-5 /boot/home/config/non-packaged/bin/backup\n"
		"@daily echo daily\n\n");

	assert(model.Tasks().size() == 2);
	assert(model.Tasks()[0].schedule == "15 9 * * 1-5");
	assert(model.Tasks()[0].command
		== "/boot/home/config/non-packaged/bin/backup");
	assert(model.Tasks()[1].schedule == "@daily");
	assert(model.Tasks()[1].command == "echo daily");

	assert(model.UpdateTask(0, "30 10 * * 1-5", "echo updated"));
	assert(model.AddTask("@reboot", "echo started"));
	assert(model.RemoveTask(1));
	assert(model.Tasks().size() == 2);
	assert(model.Serialize().find("# keep this comment\n") == 0);
	assert(model.Serialize().find("PATH=/boot/system/bin\n")
		!= std::string::npos);
	assert(model.Serialize().find("30 10 * * 1-5 echo updated\n")
		!= std::string::npos);
	assert(model.Serialize().find("@reboot echo started\n")
		!= std::string::npos);

	assert(TaskModel::IsValidSchedule("0 12 * * *"));
	assert(TaskModel::IsValidSchedule("@weekly"));
	assert(!TaskModel::IsValidSchedule("0 12 * *"));
	assert(!TaskModel::IsValidSchedule("@daily extra"));
	assert(TaskModel::IsValidCommand("echo hello"));
	assert(!TaskModel::IsValidCommand(""));
	assert(!TaskModel::IsValidCommand("echo one\necho two"));

	assert(model.AddTask("@every:3m:2026-10-31T09:15", "echo quarterly task"));
	TaskModel reloaded;
	reloaded.Load(model.Serialize());
	assert(reloaded.Tasks().size() == 3);
	assert(reloaded.Tasks()[2].schedule == "@every:3m:2026-10-31T09:15");
	assert(reloaded.Tasks()[2].command == "echo quarterly task");
	assert(reloaded.UpdateTask(2, "@every:2w:2026-11-01T09:15", "echo edited"));
	assert(reloaded.Tasks()[2].schedule == "@every:2w:2026-11-01T09:15");
	return 0;
}
//---------------------------------------------------------------------------------------------------------------------------------//
