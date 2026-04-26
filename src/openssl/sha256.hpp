#pragma once

#include <openssl/evp.h>
#include <stdexcept>

namespace sha
{
void sha256(const void* data, size_t data_size, unsigned char md_value[EVP_MAX_MD_SIZE]);

class Sha256
{
public:
    Sha256()
    {
        OpenSSL_add_all_digests();
        md = EVP_get_digestbyname(sha256);
        if (!md)
        {
            throw std::runtime_error("Unknown message digest");
        }
        mdctx = EVP_MD_CTX_create();
        EVP_DigestInit_ex(mdctx, md, NULL);
    }

    ~Sha256()
    {
        EVP_MD_CTX_destroy(mdctx);
        EVP_cleanup();
    }

    void hash(const void* data, size_t data_size, unsigned char md_value[EVP_MAX_MD_SIZE])
    {
        EVP_DigestUpdate(mdctx, data, data_size);
        unsigned int md_len;
        EVP_DigestFinal_ex(mdctx, md_value, &md_len);
    }

private:
    static constexpr char sha256[] = "SHA256";
    const EVP_MD* md{};
    EVP_MD_CTX* mdctx{};
};
} // namespace sha
