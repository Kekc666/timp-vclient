#include "data_reader.h"
#include "program_error.h"

#include <UnitTest++/UnitTest++.h>

#include <cstdio>
#include <fstream>
#include <string>

namespace {

const std::string dataFile = "reader_fixture.txt";

struct DataFile {
    ~DataFile()
    {
        std::remove(dataFile.c_str());
    }

    VectorList load(const std::string& content)
    {
        std::ofstream(dataFile) << content;
        return DataReader(dataFile).read();
    }
};

}

SUITE(ReaderPositive)
{
    TEST_FIXTURE(DataFile, OneVector)
    {
        CHECK(load("1\n3 4 -5 6\n") == VectorList({{4, -5, 6}}));
    }

    TEST_FIXTURE(DataFile, ManyVectors)
    {
        CHECK(load("3\n1 100\n2 -1 -2\n3 7 8 9\n") ==
              VectorList({{100}, {-1, -2}, {7, 8, 9}}));
    }

    TEST_FIXTURE(DataFile, Int64Limits)
    {
        CHECK(load("1\n2 -9223372036854775808 9223372036854775807\n") ==
              VectorList({{INT64_MIN, INT64_MAX}}));
    }

    TEST_FIXTURE(DataFile, NoVectors)
    {
        CHECK(load("0\n").empty());
    }
}

SUITE(ReaderNegative)
{
    TEST(AbsentFile)
    {
        CHECK_THROW(DataReader("absent.txt"), IOError);
    }

    TEST_FIXTURE(DataFile, ZeroSizeFile)
    {
        CHECK_THROW(load(""), IOError);
    }

    TEST_FIXTURE(DataFile, Int64Overflow)
    {
        CHECK_THROW(load("1\n1 9223372036854775808\n"), IOError);
    }

    TEST_FIXTURE(DataFile, LetterInsteadOfNumber)
    {
        CHECK_THROW(load("1\n2 5 x\n"), IOError);
    }

    TEST_FIXTURE(DataFile, MissingElement)
    {
        CHECK_THROW(load("1\n4 1 2 3\n"), IOError);
    }

    TEST_FIXTURE(DataFile, MissingVector)
    {
        CHECK_THROW(load("3\n1 1\n1 2\n"), IOError);
    }

    TEST_FIXTURE(DataFile, ZeroLength)
    {
        CHECK_THROW(load("1\n0\n"), IOError);
    }

    TEST_FIXTURE(DataFile, NegativeLength)
    {
        CHECK_THROW(load("1\n-2 1 2\n"), IOError);
    }

    TEST_FIXTURE(DataFile, NegativeCount)
    {
        CHECK_THROW(load("-1\n"), IOError);
    }

    TEST_FIXTURE(DataFile, TrailingData)
    {
        CHECK_THROW(load("1\n1 1\n2\n"), IOError);
    }
}
