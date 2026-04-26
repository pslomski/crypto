#include "openssl/sha256.hpp"

#include <cstdio>
#include <cstring>

static void print_sha256(const unsigned char md_value[EVP_MAX_MD_SIZE])
{
    printf("SHA256 Digest: ");
    for (int i = 0; i < 32; i++)
        printf("%02x", md_value[i]);
    printf("\n");
}

int main()
{
    unsigned char md_value[EVP_MAX_MD_SIZE];
    char data[] = "Hello, World!";
    sha::sha256(data, strlen(data), md_value);
    print_sha256(md_value);
    return 0;
}
