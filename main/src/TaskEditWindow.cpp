/*
 * Copyright 2026 Calendar contributors
 * All rights reserved. Distributed under the terms of the MIT License.
 */

#include "TaskEditWindow.h"

#include <string.h>

#include <Alert.h>
#include <Button.h>
#include <Catalog.h>
#include <LayoutBuilder.h>
#include <MenuField.h>
#include <MenuItem.h>
#include <Message.h>
#include <PopUpMenu.h>
#include <String.h>
#include <StringView.h>
#include <TextControl.h>

#include "TaskModel.h"
#include "TaskSchedule.h"


#undef B_TRANSLATION_CONTEXT
#define B_TRANSLATION_CONTEXT "TaskEditWindow"

static const char kIntervalUnits[] = "ihdwmy";


TaskEditWindow::TaskEditWindow(BMessenger target, int32 taskIndex,
	const char* schedule, const char* command)
	:
	BWindow(BRect(), taskIndex < 0 ? B_TRANSLATE("New task")
								 : B_TRANSLATE("Edit task"),
		B_TITLED_WINDOW, B_NOT_ZOOMABLE | B_NOT_RESIZABLE
			| B_AUTO_UPDATE_SIZE_LIMITS),
	fTarget(target),
	fTaskIndex(taskIndex)
{
	TaskSchedule::Interval interval;
	bool hasInterval = TaskSchedule::ParseInterval(schedule, interval);
	fScheduleControl = new BTextControl("Schedule", B_TRANSLATE("Schedule:"),
		hasInterval ? "" : schedule, NULL);
	fCommandControl = new BTextControl(
		"Command", B_TRANSLATE("Command:"), command, NULL);
	fSaveButton = new BButton(
		"Save", B_TRANSLATE("Save"), new BMessage(kSavePressed));
	BPopUpMenu* presetMenu = new BPopUpMenu("SchedulePreset", true, true);
	const char* presetLabels[] = {
		B_TRANSLATE("Every minute"), B_TRANSLATE("Hourly"),
		B_TRANSLATE("Daily"), B_TRANSLATE("Weekly"),
		B_TRANSLATE("Monthly"), B_TRANSLATE("At startup")
	};
	const char* presetSchedules[] = {
		"* * * * *", "@hourly", "@daily", "@weekly", "@monthly", "@reboot"
	};
	bool markedPreset = false;
	for (size_t index = 0; index < 6; index++) {
		BMessage* preset = new BMessage(kPresetSelected);
		preset->AddString("schedule", presetSchedules[index]);
		BMenuItem* item = new BMenuItem(presetLabels[index], preset);
		presetMenu->AddItem(item);
		if (strcmp(schedule, presetSchedules[index]) == 0) {
			item->SetMarked(true);
			markedPreset = true;
		}
	}
	BMessage* intervalPreset = new BMessage(kPresetSelected);
	intervalPreset->AddBool("interval", true);
	BMenuItem* intervalItem = new BMenuItem(
		B_TRANSLATE("Every" B_UTF8_ELLIPSIS), intervalPreset);
	presetMenu->AddItem(intervalItem);
	BMenuItem* customItem = new BMenuItem(
		B_TRANSLATE("Custom"), new BMessage(kPresetSelected));
	presetMenu->AddItem(customItem);
	if (hasInterval)
		intervalItem->SetMarked(true);
	else if (!markedPreset)
		customItem->SetMarked(true);
	BMenuField* presetField = new BMenuField(
		"SchedulePresetField", B_TRANSLATE("Common schedule:"), presetMenu);

	BString count;
	count << (hasInterval ? interval.count : 1);
	fIntervalCount = new BTextControl("IntervalCount", B_TRANSLATE("Every:"),
		count.String(), NULL);
	fIntervalUnits = new BPopUpMenu("IntervalUnits", true, true);
	const char* unitLabels[] = {
		B_TRANSLATE("Minutes"), B_TRANSLATE("Hours"), B_TRANSLATE("Days"),
		B_TRANSLATE("Weeks"), B_TRANSLATE("Months"), B_TRANSLATE("Years")
	};
	for (size_t index = 0; index < sizeof(kIntervalUnits) - 1; index++) {
		BMenuItem* item = new BMenuItem(unitLabels[index], NULL);
		fIntervalUnits->AddItem(item);
		if (kIntervalUnits[index] == (hasInterval ? interval.unit : 'm'))
			item->SetMarked(true);
	}
	fIntervalUnitField = new BMenuField("IntervalUnitField", NULL, fIntervalUnits);

	BString firstRun;
	if (hasInterval) {
		firstRun.SetToFormat("%04d-%02d-%02d %02d:%02d", interval.year,
			interval.month, interval.day, interval.hour, interval.minute);
	}
	fFirstRunControl = new BTextControl("FirstRun",
		B_TRANSLATE("First run (YYYY-MM-DD HH:MM):"), firstRun.String(), NULL);

	BLayoutBuilder::Group<>(this, B_VERTICAL, B_USE_DEFAULT_SPACING)
		.SetInsets(B_USE_WINDOW_INSETS)
		.Add(presetField)
		.Add(fScheduleControl)
		.Add(new BStringView("ScheduleHelp",
			B_TRANSLATE("Use five schedule fields, for example 0 9 * * 1-5, "
				"or a nickname such as @daily.")))
		.AddGroup(B_HORIZONTAL, B_USE_DEFAULT_SPACING)
			.Add(fIntervalCount)
			.Add(fIntervalUnitField)
			.End()
		.Add(fFirstRunControl)
		.Add(fCommandControl)
		.AddGroup(B_HORIZONTAL, B_USE_DEFAULT_SPACING)
			.AddGlue()
			.Add(new BButton(
				"Cancel", B_TRANSLATE("Cancel"), new BMessage(kCancelPressed)))
			.Add(fSaveButton)
			.End()
		.End();

	SetDefaultButton(fSaveButton);
	fScheduleControl->SetExplicitMinSize(BSize(420, B_SIZE_UNSET));
	_SetIntervalMode(hasInterval);
	CenterOnScreen();
}
//---------------------------------------------------------------------------------------------------------------------------------//


void
TaskEditWindow::MessageReceived(BMessage* message)
{
	switch (message->what) {
		case kSavePressed:
			_Save();
			break;
		case kCancelPressed:
			PostMessage(B_QUIT_REQUESTED);
			break;
		case kPresetSelected:
		{
			const char* schedule = message->GetString("schedule", NULL);
			if (schedule != NULL)
				fScheduleControl->SetText(schedule);
			_SetIntervalMode(message->GetBool("interval", false));
			break;
		}
		default:
			BWindow::MessageReceived(message);
			break;
	}
}
//---------------------------------------------------------------------------------------------------------------------------------//


bool
TaskEditWindow::QuitRequested()
{
	fTarget.SendMessage(kTaskEditClosed);
	return true;
}
//---------------------------------------------------------------------------------------------------------------------------------//


void
TaskEditWindow::_SetIntervalMode(bool enabled)
{
	fIntervalMode = enabled;
	fScheduleControl->SetEnabled(!enabled);
	fIntervalCount->SetEnabled(enabled);
	fIntervalUnitField->SetEnabled(enabled);
	fFirstRunControl->SetEnabled(enabled);
	(enabled ? fIntervalCount : fScheduleControl)->MakeFocus(true);
}
//---------------------------------------------------------------------------------------------------------------------------------//


void
TaskEditWindow::_Save()
{
	BString schedule(fScheduleControl->Text());
	if (fIntervalMode) {
		BString firstRun(fFirstRunControl->Text());
		if (firstRun.Length() == 16 && firstRun.ByteAt(10) == ' ')
			firstRun.ReplaceFirst(" ", "T");
		int32 unit = fIntervalUnits->IndexOf(fIntervalUnits->FindMarked());
		schedule.Truncate(0);
		if (unit >= 0 && unit < (int32)sizeof(kIntervalUnits) - 1) {
			schedule.SetToFormat("@every:%s%c:%s", fIntervalCount->Text(),
				kIntervalUnits[unit], firstRun.String());
		}
	}
	const char* command = fCommandControl->Text();
	if (!TaskModel::IsValidSchedule(schedule.String())) {
		BAlert* alert = new BAlert(B_TRANSLATE("Invalid schedule"),
			fIntervalMode
				? B_TRANSLATE("Enter a positive whole number and a valid first run "
					"date and time in YYYY-MM-DD HH:MM format.")
				: B_TRANSLATE("Enter five schedule fields or one nickname such "
					"as @daily."),
			B_TRANSLATE("OK"), NULL, NULL, B_WIDTH_AS_USUAL, B_WARNING_ALERT);
		alert->Go();
		(fIntervalMode ? fIntervalCount : fScheduleControl)->MakeFocus(true);
		return;
	}
	if (!TaskModel::IsValidCommand(command)) {
		BAlert* alert = new BAlert(B_TRANSLATE("Invalid command"),
			B_TRANSLATE("Enter the command that this task should run."),
			B_TRANSLATE("OK"), NULL, NULL, B_WIDTH_AS_USUAL, B_WARNING_ALERT);
		alert->Go();
		fCommandControl->MakeFocus(true);
		return;
	}

	BMessage save(kTaskEditSaved);
	save.AddInt32("taskIndex", fTaskIndex);
	save.AddString("schedule", schedule.String());
	save.AddString("command", command);
	BMessage reply;
	status_t result = fTarget.SendMessage(&save, &reply);
	if (result == B_OK && reply.GetInt32("status", B_ERROR) == B_OK)
		PostMessage(B_QUIT_REQUESTED);
}
//---------------------------------------------------------------------------------------------------------------------------------//
