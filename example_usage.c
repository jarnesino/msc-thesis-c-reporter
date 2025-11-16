#include "event_reporter.h"
#include <stdio.h>

typedef struct {
    int time;
} Clock;

void clock_init(Clock *clock) {
    clock->time = 0;
}

int current_time(Clock *clock) {
    clock->time = (clock->time) + 1;
    return clock->time;
}

int main() {
    EventReporter event_reporter;
    Clock clock;
    clock_init(&clock);

    int result = event_reporter_init_file(&event_reporter, "workflow_events.log");
    if (result != 0) {
        fprintf(stderr, "Failed to initialize reporter with file\n");
        return 1;
    }

    report_declared_variable(
        &event_reporter, "fail_safe_lock", "bool", current_time(&clock));
    report_variable_value_assigned(
        &event_reporter, "fail_safe_lock", "False", current_time(&clock));

    report_declared_variable(
        &event_reporter, "stage", "int", current_time(&clock));
    report_variable_value_assigned(
        &event_reporter, "stage", "1", current_time(&clock));

    report_task_started(
        &event_reporter, "Initiate pressure measurements", current_time(&clock));
    report_checkpoint_reached(
        &event_reporter, "Control failsafe", current_time(&clock));
    report_declared_variable(
        &event_reporter, "pressure", "int", current_time(&clock));
    report_variable_value_assigned(
        &event_reporter, "pressure", "156", current_time(&clock));
    report_component_event(
        &event_reporter, "display", "display_write,156", current_time(&clock));
    report_task_finished(
        &event_reporter, "Initiate pressure measurements", current_time(&clock));

    return 0;
}
