#include <stdbool.h>
#include <stdio.h>

#include "./testing.h"
#include <standardloop/logger.h>

// typedef struct
// {

// } TestOptions;

// static TestOptions options = {};

struct TestingResults
{
    u_int64_t passed;
    u_int64_t failed;
    u_int64_t skipped;
};

static struct TestingResults RESULTS = {.skipped = 0, .failed = 0, .passed = 0};

struct LoggerOptions STANDARD_OPTIONS = {.log_level = TRACE,
                                         .log_type = STANDARD_FMT,
                                         .timestamp = false,
                                         .flush = true,
                                         .newline = true,
                                         .color = true,
                                         .display_level = false};

struct LoggerOptions TIMESTAMP_OPTIONS = {.log_level = TRACE,
                                          .log_type = STANDARD_FMT,
                                          .timestamp = true,
                                          .flush = true,
                                          .newline = true,
                                          .color = true,
                                          .display_level = false};

extern void TestingInit()
{
    LoggerInit(TIMESTAMP_OPTIONS);
    Log(TRACE, "Starting test run.....");
    LoggerInit(STANDARD_OPTIONS);
}

extern void Testing(bool run, const char *name, bool condition,
                    const char *expr, const char *file, int line)
{
    LoggerInit(STANDARD_OPTIONS);
    if (run)
    {
        if (!condition)
        {
            RESULTS.failed++;

            Log(ERROR, "Test: \"%s\" Failed! (%s) in %s at line %d", name, expr,
                file, line);
        }
        else
        {
            RESULTS.passed++;
            // Log(DEBUG, "\"%s\" Passed! (%s) in %s at line %d", name, expr,
            // file,
            //     line);
        }
    }
    else
    {
        RESULTS.skipped++;
        Log(WARN, "Test: \"%s\" Skipped! (%s) in %s at line %d", name, expr,
            file, line);
    }
}

static void testingSummary()
{
    LoggerInit(STANDARD_OPTIONS);
    Log(TRACE, "--------results--------");
    Log(DEBUG, "passed:   %d", RESULTS.passed);
    Log(ERROR, "failed:   %d", RESULTS.failed);
    Log(WARN, "skipped:  %d", RESULTS.skipped);
    Log(TRACE, "-----------------------");
}

extern void TestingTearDown()
{
    testingSummary();
    LoggerInit(TIMESTAMP_OPTIONS);
    Log(TRACE, "Done!");
}
