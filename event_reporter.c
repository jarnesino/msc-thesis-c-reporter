#include "event_reporter.h"
#include <string.h>

int event_reporter_init(EventReporter *reporter, FILE *output) {
    if (reporter == NULL) {
        return -1;
    }

    reporter->output = output;
    reporter->owns_file = 0;
    return 0;
}

int event_reporter_init_file(EventReporter *reporter, const char *filename) {
    if (reporter == NULL || filename == NULL) {
        return -1;
    }

    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        return -1;
    }

    reporter->output = f;
    reporter->owns_file = 1;
    return 0;
}

int event_reporter_init_null(EventReporter *reporter) {
    if (reporter == NULL) {
        return -1;
    }

    reporter->output = NULL;
    reporter->owns_file = 0;
    return 0;
}

void event_reporter_cleanup(EventReporter *reporter) {
    if (reporter == NULL) {
        return;
    }

    if (reporter->owns_file && reporter->output != NULL) {
        fclose(reporter->output);
    }

    reporter->output = NULL;
    reporter->owns_file = 0;
}

int report_task_started(EventReporter *reporter,
                                 const char *task_name,
                                 int time) {
    if (reporter == NULL || task_name == NULL) {
        return -1;
    }

    if (reporter->output == NULL) {
        return 0;
    }

    if (fprintf(reporter->output, "%i,workflow_event,task_started,%s\n",
                time, task_name) < 0) {
        return -1;
    }

    fflush(reporter->output);
    return 0;
}

int report_task_finished(EventReporter *reporter,
                                  const char *task_name,
                                  int time) {
    if (reporter == NULL || task_name == NULL) {
        return -1;
    }

    if (reporter->output == NULL) {
        return 0;
    }

    if (fprintf(reporter->output, "%i,workflow_event,task_finished,%s\n",
                time, task_name) < 0) {
        return -1;
    }

    fflush(reporter->output);
    return 0;
}

int report_declared_variable(EventReporter *reporter,
                                     const char *variable_name,
                                     const char *variable_type,
                                     int time) {
    if (reporter == NULL || variable_name == NULL || variable_type == NULL) {
        return -1;
    }

    if (reporter->output == NULL) {
        return 0;
    }

    if (fprintf(reporter->output, "%i,workflow_event,declare_variable,%s,%s\n",
                time, variable_name, variable_type) < 0) {
        return -1;
    }

    fflush(reporter->output);
    return 0;
}

int report_checkpoint_reached(EventReporter *reporter,
                                       const char *checkpoint_name,
                                       int time) {
    if (reporter == NULL || checkpoint_name == NULL) {
        return -1;
    }

    if (reporter->output == NULL) {
        return 0;
    }

    if (fprintf(reporter->output, "%i,workflow_event,checkpoint_reached,%s\n",
                time, checkpoint_name) < 0) {
        return -1;
    }

    fflush(reporter->output);
    return 0;
}

int report_variable_value_assigned(EventReporter *reporter,
                                           const char *variable_name,
                                           const char *variable_value,
                                           int time) {
    if (reporter == NULL || variable_name == NULL || variable_value == NULL) {
        return -1;
    }

    if (reporter->output == NULL) {
        return 0;
    }

    if (fprintf(reporter->output, "%i,workflow_event,variable_value_assigned,%s,%s\n",
                time, variable_name, variable_value) < 0) {
        return -1;
    }

    fflush(reporter->output);
    return 0;
}

int report_component_event(EventReporter *reporter,
                                    const char *component_name,
                                    const char *data,
                                    int time) {
    if (reporter == NULL || component_name == NULL || data == NULL) {
        return -1;
    }

    if (reporter->output == NULL) {
        return 0;
    }

    if (fprintf(reporter->output, "%i,component_event,%s,%s\n",
                time, component_name, data) < 0) {
        return -1;
    }

    fflush(reporter->output);
    return 0;
}

int report_invalid_event(EventReporter *reporter,
                                  const char *data,
                                  int time) {
    if (reporter == NULL || data == NULL) {
        return -1;
    }

    if (reporter->output == NULL) {
        return 0;
    }

    if (fprintf(reporter->output, "%i,invalid,%s\n",
                time, data) < 0) {
        return -1;
    }

    fflush(reporter->output);
    return 0;
}
