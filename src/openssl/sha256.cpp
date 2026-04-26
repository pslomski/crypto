#include "sha256.hpp"

namespace sha
{
void sha256(const void* data, size_t data_size, unsigned char md_value[EVP_MAX_MD_SIZE])
{
    constexpr char sha256[] = "SHA256";
    EVP_MD_CTX* mdctx;
    const EVP_MD* md;
    unsigned int md_len;

    OpenSSL_add_all_digests();

    md = EVP_get_digestbyname(sha256);

    if (!md)
    {
        exit(1);
    }

    mdctx = EVP_MD_CTX_create();
    EVP_DigestInit_ex(mdctx, md, NULL);
    EVP_DigestUpdate(mdctx, data, data_size);
    EVP_DigestFinal_ex(mdctx, md_value, &md_len);
    EVP_MD_CTX_destroy(mdctx);

    /* Call this once before exit. */
    EVP_cleanup();
}
} // namespace sha
