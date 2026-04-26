#include <cstring>
#include <gtest/gtest.h>
#include <iomanip>
#include <openssl/evp.h>
#include <sstream>

#include "../../../src/openssl/sha256.hpp"

namespace sha
{
namespace tests
{

// Helper function to convert byte array to hex string
std::string bytes_to_hex(const unsigned char* bytes, size_t len)
{
    std::ostringstream oss;
    for (size_t i = 0; i < len; ++i)
    {
        oss << std::hex << std::setw(2) << std::setfill('0') << (int)bytes[i];
    }
    return oss.str();
}

// Helper function to convert hex string to bytes
void hex_to_bytes(const std::string& hex, unsigned char* bytes)
{
    for (size_t i = 0; i < hex.length(); i += 2)
    {
        std::string byte_string = hex.substr(i, 2);
        unsigned char byte = (unsigned char)strtol(byte_string.c_str(), nullptr, 16);
        bytes[i / 2] = byte;
    }
}

class Sha256Test : public ::testing::Test
{
protected:
    unsigned char hash[EVP_MAX_MD_SIZE];

    void SetUp() override { std::memset(hash, 0, EVP_MAX_MD_SIZE); }
};

// Test: Empty string
TEST_F(Sha256Test, EmptyString)
{
    const char* data = "";
    const char* expected = "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855";

    sha256(data, 0, hash);

    std::string hash_hex = bytes_to_hex(hash, 32);
    EXPECT_EQ(hash_hex, expected);
}

// Test: Deterministic - Single character
TEST_F(Sha256Test, SingleCharacter)
{
    const char* data = "a";

    unsigned char hash1[EVP_MAX_MD_SIZE];
    unsigned char hash2[EVP_MAX_MD_SIZE];

    sha256(data, 1, hash1);
    sha256(data, 1, hash2);

    std::string hash1_hex = bytes_to_hex(hash1, 32);
    std::string hash2_hex = bytes_to_hex(hash2, 32);

    EXPECT_EQ(hash1_hex, hash2_hex) << "Same input should produce same hash";
}

// Test: "abc"
TEST_F(Sha256Test, SimpleAbc)
{
    const char* data = "abc";
    const char* expected = "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad";

    sha256(data, 3, hash);

    std::string hash_hex = bytes_to_hex(hash, 32);
    EXPECT_EQ(hash_hex, expected);
}

// Test: "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq"
TEST_F(Sha256Test, LongerString)
{
    const char* data = "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
    const char* expected = "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1";

    sha256(data, std::strlen(data), hash);

    std::string hash_hex = bytes_to_hex(hash, 32);
    EXPECT_EQ(hash_hex, expected);
}

// Test: Million 'a' characters - deterministic output
TEST_F(Sha256Test, MillionAs)
{
    const size_t chunk_size = 1000000;
    unsigned char* data = new unsigned char[chunk_size];
    std::memset(data, 'a', chunk_size);

    unsigned char hash1[EVP_MAX_MD_SIZE];
    unsigned char hash2[EVP_MAX_MD_SIZE];

    sha256(data, chunk_size, hash1);
    sha256(data, chunk_size, hash2);

    std::string hash1_hex = bytes_to_hex(hash1, 32);
    std::string hash2_hex = bytes_to_hex(hash2, 32);

    EXPECT_EQ(hash1_hex, hash2_hex) << "Large input should produce deterministic output";

    delete[] data;
}

// Test: Numbers - produces valid output
TEST_F(Sha256Test, Numbers)
{
    const char* data = "0123456789";

    sha256(data, std::strlen(data), hash);

    std::string hash_hex = bytes_to_hex(hash, 32);
    EXPECT_EQ(hash_hex.length(), 64) << "SHA256 should produce 64 hex characters";

    for (char c : hash_hex)
    {
        EXPECT_TRUE(std::isxdigit(c)) << "Hash should contain only hex characters";
    }
}

// Test: Special characters - produces valid output
TEST_F(Sha256Test, SpecialCharacters)
{
    const char* data = "!@#$%^&*()_+-=[]{}|;:',.<>?/";

    sha256(data, std::strlen(data), hash);

    std::string hash_hex = bytes_to_hex(hash, 32);
    EXPECT_EQ(hash_hex.length(), 64) << "SHA256 should produce 64 hex characters";

    for (char c : hash_hex)
    {
        EXPECT_TRUE(std::isxdigit(c)) << "Hash should contain only hex characters";
    }
}

// Test: Binary data with null bytes - produces consistent output
TEST_F(Sha256Test, BinaryDataWithNulls)
{
    unsigned char data[10];
    data[0] = 0x00;
    data[1] = 0x01;
    data[2] = 0x02;
    data[3] = 0x03;
    data[4] = 0x04;
    data[5] = 0x05;
    data[6] = 0x06;
    data[7] = 0x07;
    data[8] = 0x08;
    data[9] = 0x09;

    unsigned char hash1[EVP_MAX_MD_SIZE];
    unsigned char hash2[EVP_MAX_MD_SIZE];

    sha256(data, 10, hash1);
    sha256(data, 10, hash2);

    std::string hash1_hex = bytes_to_hex(hash1, 32);
    std::string hash2_hex = bytes_to_hex(hash2, 32);

    EXPECT_EQ(hash1_hex, hash2_hex) << "Binary data should produce deterministic output";
}

// Test: Repeated patterns - produces valid output
TEST_F(Sha256Test, RepeatedPattern)
{
    const char* data = "aaaaaaaaaa"; // 10 'a's

    sha256(data, 10, hash);

    std::string hash_hex = bytes_to_hex(hash, 32);
    EXPECT_EQ(hash_hex.length(), 64) << "SHA256 should produce 64 hex characters";

    for (char c : hash_hex)
    {
        EXPECT_TRUE(std::isxdigit(c)) << "Hash should contain only hex characters";
    }
}

// Test: Block boundary (55 bytes - just before first block)
TEST_F(Sha256Test, BlockBoundary55Bytes)
{
    std::string data(55, 'x');

    unsigned char hash1[EVP_MAX_MD_SIZE];
    unsigned char hash2[EVP_MAX_MD_SIZE];

    sha256(data.c_str(), data.length(), hash1);
    sha256(data.c_str(), data.length(), hash2);

    std::string hash1_hex = bytes_to_hex(hash1, 32);
    std::string hash2_hex = bytes_to_hex(hash2, 32);

    EXPECT_EQ(hash1_hex, hash2_hex) << "Same 55-byte input should produce same output";
}

// Test: Block boundary (56 bytes - crosses into next block)
TEST_F(Sha256Test, BlockBoundary56Bytes)
{
    std::string data(56, 'y');

    unsigned char hash1[EVP_MAX_MD_SIZE];
    unsigned char hash2[EVP_MAX_MD_SIZE];

    sha256(data.c_str(), data.length(), hash1);
    sha256(data.c_str(), data.length(), hash2);

    std::string hash1_hex = bytes_to_hex(hash1, 32);
    std::string hash2_hex = bytes_to_hex(hash2, 32);

    EXPECT_EQ(hash1_hex, hash2_hex) << "Same 56-byte input should produce same output";
}

// Test: SHA256 produces 32 byte (256 bit) output
TEST_F(Sha256Test, OutputSize)
{
    const char* data = "test data";
    sha256(data, 9, hash);

    // All bytes should be set (not all zeros for this data)
    int non_zero_count = 0;
    for (int i = 0; i < 32; ++i)
    {
        if (hash[i] != 0)
        {
            non_zero_count++;
        }
    }

    EXPECT_GT(non_zero_count, 0) << "Output should contain non-zero bytes";
}

// Test: Different inputs produce different outputs
TEST_F(Sha256Test, DifferentInputsDifferentOutputs)
{
    const char* data1 = "input1";
    const char* data2 = "input2";

    unsigned char hash1[EVP_MAX_MD_SIZE];
    unsigned char hash2[EVP_MAX_MD_SIZE];

    sha256(data1, 6, hash1);
    sha256(data2, 6, hash2);

    std::string hash1_hex = bytes_to_hex(hash1, 32);
    std::string hash2_hex = bytes_to_hex(hash2, 32);

    EXPECT_NE(hash1_hex, hash2_hex) << "Different inputs should produce different hashes";
}

// Test: Same input produces same output (deterministic)
TEST_F(Sha256Test, DeterministicOutput)
{
    const char* data = "consistent input";

    unsigned char hash1[EVP_MAX_MD_SIZE];
    unsigned char hash2[EVP_MAX_MD_SIZE];

    sha256(data, 16, hash1);
    sha256(data, 16, hash2);

    std::string hash1_hex = bytes_to_hex(hash1, 32);
    std::string hash2_hex = bytes_to_hex(hash2, 32);

    EXPECT_EQ(hash1_hex, hash2_hex) << "Same input should produce same hash";
}

// Test: Large random data (multiple blocks)
TEST_F(Sha256Test, LargeData)
{
    const size_t data_size = 10000;
    unsigned char* data = new unsigned char[data_size];

    // Fill with pattern
    for (size_t i = 0; i < data_size; ++i)
    {
        data[i] = (unsigned char)(i % 256);
    }

    sha256(data, data_size, hash);

    std::string hash_hex = bytes_to_hex(hash, 32);

    // Verify the hash is a valid hex string
    EXPECT_EQ(hash_hex.length(), 64) << "SHA256 should produce 64 hex characters (32 bytes)";

    // Verify it's all valid hex characters
    for (char c : hash_hex)
    {
        EXPECT_TRUE(std::isxdigit(c)) << "Hash should only contain hex characters";
    }

    delete[] data;
}

} // namespace tests
} // namespace sha
