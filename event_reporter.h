#ifndef EVENT_REPORTER_H
#define EVENT_REPORTER_H

#include <stdio.h>

typedef struct {
    FILE *output;
    int owns_file;
} EventReporter;

int event_reporter_init(EventReporter *reporter, FILE *output);

int event_reporter_init_file(EventReporter *reporter, const char *filename);

int event_reporter_init_null(EventReporter *reporter);

void event_reporter_cleanup(EventReporter *reporter);

int report_task_started(EventReporter *reporter,
                                 const char *task_name,
                                 int time);

int report_task_finished(EventReporter *reporter,
                                  const char *task_name,
                                  int time);

int report_declared_variable(EventReporter *reporter,
                                     const char *variable_name,
                                     const char *variable_type,
                                     int time);

int report_checkpoint_reached(EventReporter *reporter,
                                       const char *checkpoint_name,
                                       int time);

int report_variable_value_assigned(EventReporter *reporter,
                                           const char *variable_name,
                                           const char *variable_value,
                                           int time);

int report_component_event(EventReporter *reporter,
                                    const char *component_name,
                                    const char *data,
                                    int time);

int report_invalid_event(EventReporter *reporter,
                                  const char *data,
                                  int time);

#endif /* EVENT_REPORTER_H */
