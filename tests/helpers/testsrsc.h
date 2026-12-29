#ifndef TEASE_TESTS_HELPERS_TESTSRSC_H
#define TEASE_TESTS_HELPERS_TESTSRSC_H

#include <string>

class TestsRsc
{

public:
    static std::string getPathExternalRsc(const std::string &filename);
};

#endif // TEASE_TESTS_HELPERS_TESTSRSC_H