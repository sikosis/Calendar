# Calendar application build using Haiku's makefile-engine.
.DEFAULT_GOAL := default

NAME = Calendar
TYPE = APP
APP_MIME_SIG = application/x-vnd.hcalendar

SRCS = \
	main/src/AboutWindow.cpp \
	main/src/App.cpp \
	main/src/CalendarDeskbarView.cpp \
	main/src/CategoryWindow.cpp \
	main/src/ColorPreview.cpp \
	main/src/CategoryEditWindow.cpp \
	main/src/CategoryListItem.cpp \
	main/src/CalendarMenuWindow.cpp \
	main/src/DateHeaderButton.cpp \
	main/src/EventListView.cpp \
	main/src/EventListItem.cpp \
	main/src/EventTabView.cpp \
	main/src/EventWindow.cpp \
	main/src/PreferenceWindow.cpp \
	main/src/NotificationLoop.cpp \
	main/src/MainWindow.cpp \
	main/src/MainView.cpp \
	main/src/NoteEditWindow.cpp \
	main/src/NoteStore.cpp \
	main/src/NotesWindow.cpp \
	main/src/NoteView.cpp \
	main/src/NoteWindow.cpp \
	main/src/CalendarView.cpp \
	main/src/Preferences.cpp \
	main/src/SidePanelView.cpp \
	main/src/TaskEditWindow.cpp \
	main/src/TaskLauncher.cpp \
	main/src/TaskStore.cpp \
	main/src/TasksWindow.cpp \
	main/src/utils/ClockTime.cpp \
	main/src/utils/ColorConverter.cpp \
	main/src/utils/LifeProgress.cpp \
	main/src/utils/NoteModel.cpp \
	main/src/utils/TaskModel.cpp \
	main/src/utils/TaskSchedule.cpp \
	main/src/utils/ScriptingUtils.cpp \
	main/src/utils/ICal.cpp \
	main/src/utils/ReminderTime.cpp \
	main/src/utils/ResourceLoader.cpp \
	main/src/utils/TimeInterval.cpp \
	main/src/utils/YearProgress.cpp \
	main/src/model/Category.cpp \
	main/src/model/Event.cpp \
	main/src/db/QueryDBManager.cpp

RDEFS = main/src/calendar.rdef

LIBS = be tracker shared localestub bnetapi network netservices $(STDCPPLIBS)
SYSTEM_INCLUDE_PATHS = \
	$(shell findpaths -e B_FIND_PATH_HEADERS_DIRECTORY private/interface) \
	$(shell findpaths -e B_FIND_PATH_HEADERS_DIRECTORY private/netservices) \
	$(shell findpaths -e B_FIND_PATH_HEADERS_DIRECTORY private/shared) \
	$(shell findpaths -e B_FIND_PATH_HEADERS_DIRECTORY private/support)

OPTIMIZE := FULL
LOCALES = ca cs de en_GB en eo es fur it ro sv tr

ifndef DEVEL_DIRECTORY
DEVEL_DIRECTORY := \
	$(shell findpaths -r makefile_engine B_FIND_PATH_DEVELOP_DIRECTORY 2>/dev/null)
ifeq ($(wildcard $(DEVEL_DIRECTORY)/etc/makefile-engine),)
DEVEL_DIRECTORY := /boot/system/develop
endif
endif

MAKEFILE_ENGINE := $(DEVEL_DIRECTORY)/etc/makefile-engine
ifeq ($(wildcard $(MAKEFILE_ENGINE)),)
$(error Haiku's makefile-engine is missing. Build on Haiku with the makefile_engine package installed)
endif
include $(MAKEFILE_ENGINE)

.PHONY: hpkg print-build-target

hpkg:
	./packaging/build-hpkg.sh --publish

print-build-target:
	@printf '%s\n' "$(TARGET)"
