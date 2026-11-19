#include "authenticator.h"
#include "program_error.h"

#include <UnitTest++/UnitTest++.h>

#include <cstdio>
#include <fstream>
#include <string>

namespace {

const std::string credentialsFile = "credentials_fixture.conf";

struct CredentialsFile {
    ~CredentialsFile()
    {
        std::remove(credentialsFile.c_str());
    }

    Authenticator load(const std::string& content)
    {
        std::ofstream(credentialsFile) << content;
        return Authenticator::fromFile(credentialsFile);
    }
};

}

SUITE(Salt)
{
    TEST(LengthAndAlphabet)
    {
        const std::string salt = Authenticator::generateSalt();
        CHECK_EQUAL(16u, salt.size());
        CHECK(salt.find_first_not_of("0123456789ABCDEF") == std::string::npos);
    }

    TEST(Uniqueness)
    {
        CHECK(Authenticator::generateSalt() != Authenticator::generateSalt());
    }
}

SUITE(Digest)
{
    TEST(KnownValue)
    {
        CHECK_EQUAL("DECB0B55C484492F86028C21BB08240C351492795B21100EB9912DCB",
                    Authenticator::digest("00000000000000FF", "P@ssW0rd"));
    }

    TEST(MessageLayout)
    {
        const Authenticator authenticator("user", "P@ssW0rd");
        CHECK_EQUAL("user00000000000000FFDECB0B55C484492F86028C21BB08240C351492"
                    "795B21100EB9912DCB",
                    authenticator.message("00000000000000FF"));
    }

    TEST(MessageLength)
    {
        CHECK_EQUAL(4u + 16u + 56u,
                    Authenticator("user", "P@ssW0rd").message().size());
    }
}

SUITE(CredentialsFileTests)
{
    TEST_FIXTURE(CredentialsFile, LoginAndPassword)
    {
        CHECK_EQUAL("user", load("user\nP@ssW0rd\n").login());
    }

    TEST(FileAbsent)
    {
        CHECK_THROW(Authenticator::fromFile("absent.conf"), IOError);
    }

    TEST_FIXTURE(CredentialsFile, PasswordLineMissing)
    {
        CHECK_THROW(load("user\n"), IOError);
    }

    TEST_FIXTURE(CredentialsFile, EmptyLogin)
    {
        CHECK_THROW(load("\nP@ssW0rd\n"), IOError);
    }
}
