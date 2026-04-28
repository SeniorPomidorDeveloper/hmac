#include "hmac_sha256.h"
#include <algorithm>
#include <cstring>
#include <openssl/crypto.h>
#include <stdexcept>

HmacSha256::~HmacSha256()
{
    OPENSSL_cleanse(ipad_key_.data(), ipad_key_.size());
    OPENSSL_cleanse(opad_key_.data(), opad_key_.size());
    if (ctx_)
    {
        EVP_MD_CTX_free(ctx_);
        ctx_ = nullptr;
    }
}

void HmacSha256::SetKey(Bytes key)
{
    ABytes<SHA256_BLOCK_SIZE> k_prime{};

    if (key.size() > SHA256_BLOCK_SIZE)
    {
        unsigned char hash[SHA256_DIGEST_SIZE];
        unsigned int hash_len = 0;
        EVP_MD_CTX *tmp = EVP_MD_CTX_new();
        if (!tmp)
        {
            throw std::runtime_error("EVP_MD_CTX_new failed");
        }
        EVP_DigestInit_ex(tmp, EVP_sha256(), nullptr);
        EVP_DigestUpdate(tmp, key.data(), key.size());
        EVP_DigestFinal_ex(tmp, hash, &hash_len);
        EVP_MD_CTX_free(tmp);
        std::copy(hash,
                  hash + SHA256_DIGEST_SIZE,
                  reinterpret_cast<unsigned char *>(k_prime.data()));
        OPENSSL_cleanse(hash, SHA256_DIGEST_SIZE);
    }
    else
    {
        std::copy(key.begin(), key.end(), k_prime.begin());
    }

    std::transform(k_prime.begin(),
                   k_prime.end(),
                   ipad_key_.begin(),
                   [](auto b)
                   {
                       return b ^ kIpadByte;
                   });
    std::transform(k_prime.begin(),
                   k_prime.end(),
                   opad_key_.begin(),
                   [](auto b)
                   {
                       return b ^ kOpadByte;
                   });

    OPENSSL_cleanse(k_prime.data(), k_prime.size());
    key_set_ = true;

    Reset();
}

void HmacSha256::Reset()
{
    if (!key_set_)
    {
        return;
    }

    if (!ctx_)
    {
        ctx_ = EVP_MD_CTX_new();
        if (!ctx_)
        {
            throw std::runtime_error("EVP_MD_CTX_new failed");
        }
    }
    else
    {
        EVP_MD_CTX_reset(ctx_);
    }
    EVP_DigestInit_ex(ctx_, EVP_sha256(), nullptr);
    EVP_DigestUpdate(ctx_, ipad_key_.data(), SHA256_BLOCK_SIZE);
}

void HmacSha256::MacAddBlock(Bytes block)
{
    if (!ctx_)
    {
        throw std::runtime_error("Key not set");
    }
    if (!block.empty())
    {
        EVP_DigestUpdate(ctx_, block.data(), block.size());
    }
}

VBytes HmacSha256::MacFinalize()
{
    if (!ctx_)
    {
        throw std::runtime_error("Key not set");
    }

    unsigned char inner_hash[SHA256_DIGEST_SIZE];
    unsigned int inner_len = 0;
    EVP_DigestFinal_ex(ctx_, inner_hash, &inner_len);

    EVP_MD_CTX_reset(ctx_);
    EVP_DigestInit_ex(ctx_, EVP_sha256(), nullptr);
    EVP_DigestUpdate(ctx_, opad_key_.data(), SHA256_BLOCK_SIZE);
    EVP_DigestUpdate(ctx_, inner_hash, SHA256_DIGEST_SIZE);

    unsigned char outer_hash[SHA256_DIGEST_SIZE];
    unsigned int outer_len = 0;
    EVP_DigestFinal_ex(ctx_, outer_hash, &outer_len);

    OPENSSL_cleanse(inner_hash, SHA256_DIGEST_SIZE);

    VBytes result(SHA256_DIGEST_SIZE);
    std::copy(outer_hash,
              outer_hash + SHA256_DIGEST_SIZE,
              reinterpret_cast<unsigned char *>(result.data()));

    OPENSSL_cleanse(outer_hash, SHA256_DIGEST_SIZE);

    Reset();
    return result;
}

VBytes HmacSha256::ComputeMac(Bytes data)
{
    Reset();
    if (!data.empty())
    {
        MacAddBlock(data);
    }
    return MacFinalize();
}

bool HmacSha256::VerifyMac(Bytes data, Bytes tag)
{
    auto computed = ComputeMac(data);
    if (computed.size() != tag.size())
    {
        return false;
    }
    return CRYPTO_memcmp(computed.data(), tag.data(), tag.size()) == 0;
}
