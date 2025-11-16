#include "event_reporter.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>

static int file_contains(const char *filename, const char *expected) {
    FILE *f = fopen(filename, "r");
    if (!f) return 0;

    char buffer[1024];
    int found = 0;

    while (fgets(buffer, sizeof(buffer), f)) {
        if (strstr(buffer, expected)) {
            found = 1;
            break;
        }
    }

    fclose(f);
    return found;
}

static int count_lines(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return -1;

    int count = 0;
    char buffer[1024];

    while (fgets(buffer, sizeof(buffer), f)) {
        count++;
    }

    fclose(f);
    return count;
}

int time = 1;

void test_task_events() {
    printf("Testing task events...\n");
    EventReporter reporter;
    const char *filename = "test_task_events.log";

    assert(event_reporter_init_file(&reporter, filename) == 0);

    assert(report_task_started(&reporter, "test_task", time) == 0);
    assert(report_task_finished(&reporter, "test_task", time) == 0);

    event_reporter_cleanup(&reporter);

    assert(file_contains(filename, "workflow_event,task_started,test_task"));
    assert(file_contains(filename, "workflow_event,task_finished,test_task"));
    assert(count_lines(filename) == 2);

    remove(filename);
    printf("[OK] Task events passed\n");
}

void test_variable_events() {
    printf("Testing variable events...\n");
    EventReporter reporter;
    const char *filename = "test_variable_events.log";

    assert(event_reporter_init_file(&reporter, filename) == 0);

    assert(report_declared_variable(&reporter, "x", "int", time) == 0);
    assert(report_variable_value_assigned(&reporter, "x", "42", time) == 0);
    assert(report_declared_variable(&reporter, "name", "string", time) == 0);
    assert(report_variable_value_assigned(&reporter, "name", "test", time) == 0);

    event_reporter_cleanup(&reporter);

    assert(file_contains(filename, "declare_variable,x,int"));
    assert(file_contains(filename, "variable_value_assigned,x,42"));
    assert(file_contains(filename, "declare_variable,name,string"));
    assert(file_contains(filename, "variable_value_assigned,name,test"));
    assert(count_lines(filename) == 4);

    remove(filename);
    printf("[OK] Variable events passed\n");
}

void test_checkpoint_events() {
    printf("Testing checkpoint events...\n");
    EventReporter reporter;
    const char *filename = "test_checkpoint_events.log";

    assert(event_reporter_init_file(&reporter, filename) == 0);

    assert(report_checkpoint_reached(&reporter, "start", time) == 0);
    assert(report_checkpoint_reached(&reporter, "middle", time) == 0);
    assert(report_checkpoint_reached(&reporter, "end", time) == 0);

    event_reporter_cleanup(&reporter);

    assert(file_contains(filename, "checkpoint_reached,start"));
    assert(file_contains(filename, "checkpoint_reached,middle"));
    assert(file_contains(filename, "checkpoint_reached,end"));
    assert(count_lines(filename) == 3);

    remove(filename);
    printf("[OK] Checkpoint events passed\n");
}

void test_component_events() {
    printf("Testing component events...\n");
    EventReporter reporter;
    const char *filename = "test_component_events.log";

    assert(event_reporter_init_file(&reporter, filename) == 0);

    assert(report_component_event(&reporter, "sensor", "sensor_turn_on", time) == 0);
    assert(report_component_event(&reporter, "motor", "motor_slow", time) == 0);

    event_reporter_cleanup(&reporter);

    assert(file_contains(filename, "component_event,sensor,sensor_turn_on"));
    assert(file_contains(filename, "component_event,motor,motor_slow"));
    assert(count_lines(filename) == 2);

    remove(filename);
    printf("[OK] Component events passed\n");
}

void test_invalid_events() {
    printf("Testing invalid events...\n");
    EventReporter reporter;
    const char *filename = "test_invalid_events.log";

    assert(event_reporter_init_file(&reporter, filename) == 0);

    assert(report_invalid_event(&reporter, "malformed_data", time) == 0);

    event_reporter_cleanup(&reporter);

    assert(file_contains(filename, "invalid,malformed_data"));
    assert(count_lines(filename) == 1);

    remove(filename);
    printf("[OK] Invalid events passed\n");
}

void test_null_reporter() {
    printf("Testing null reporter...\n");
    EventReporter reporter;

    assert(event_reporter_init_null(&reporter) == 0);

    assert(report_task_started(&reporter, "task", time) == 0);
    assert(report_task_finished(&reporter, "task", time) == 0);
    assert(report_declared_variable(&reporter, "x", "int", time) == 0);

    event_reporter_cleanup(&reporter);

    printf("[OK] Null reporter passed\n");
}

void test_error_handling() {
    printf("Testing error handling...\n");
    EventReporter reporter;

    assert(event_reporter_init_file(&reporter, "/invalid/path/file.log") == -1);

    assert(report_task_started(NULL, "task", time) == -1);
    assert(report_task_started(&reporter, NULL, time) == -1);

    printf("[OK] Error handling passed\n");
}

void test_mixed_events() {
    printf("Testing mixed event workflow...\n");
    EventReporter reporter;
    const char *filename = "test_mixed_events.log";

    assert(event_reporter_init_file(&reporter, filename) == 0);

    report_task_started(&reporter, "initialize", time);
    report_declared_variable(&reporter, "status", "string", time);
    report_variable_value_assigned(&reporter, "status", "initializing", time);
    report_checkpoint_reached(&reporter, "init_complete", time);
    report_task_finished(&reporter, "initialize", time);

    report_task_started(&reporter, "process", time);
    report_component_event(&reporter, "processor", "data=input.csv", time);
    report_variable_value_assigned(&reporter, "status", "processing", time);
    report_checkpoint_reached(&reporter, "halfway", time);
    report_task_finished(&reporter, "process", time);

    report_task_started(&reporter, "finalize", time);
    report_variable_value_assigned(&reporter, "status", "complete", time);
    report_checkpoint_reached(&reporter, "done", time);
    report_task_finished(&reporter, "finalize", time);

    event_reporter_cleanup(&reporter);

    assert(count_lines(filename) == 14);

    remove(filename);
    printf("[OK] Mixed events workflow passed\n");
}

int main() {
    printf("\n*** Event Reporter Test Suite\n\n");

    test_task_events();
    test_variable_events();
    test_checkpoint_events();
    test_component_events();
    test_invalid_events();
    test_null_reporter();
    test_error_handling();
    test_mixed_events();

    printf("\n*** All tests passed!\n\n");

    return 0;
}
