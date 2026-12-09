#pragma once

#include <cstdio>
#include <string>

struct TestStats
{
    int passed = 0;
    int failed = 0;
};

inline TestStats g_stats;

inline void check_impl( bool cond, const char * expr, const char * file, int line)
{
    if ( cond)
    {
        ++g_stats.passed;
        return;
    }

    ++g_stats.failed;
    std::fprintf( stderr, "FAIL %s:%d: %s\n", file, line, expr);
}

#define CHECK( cond) check_impl( static_cast< bool>( cond), #cond, __FILE__, __LINE__)

void test_thString();
void test_thObject();
void test_thItemList();
void test_thFile();
void test_thDialogFilter();
