#ifndef HMAC_SHA256_H
#define HMAC_SHA256_H

#include "types.h"
#include <openssl/evp.h>

class HmacSha256
{
    public:
        static constexpr std::byte kIpadByte{0x36};
        static constexpr std::byte kOpadByte{0x5C};

        HmacSha256() = default;
        ~HmacSha256();

        HmacSha256(const HmacSha256 &) = delete;
        HmacSha256 &operator=(const HmacSha256 &) = delete;

        void SetKey(Bytes key);
        void MacAddBlock(Bytes block);
        VBytes MacFinalize();
        VBytes ComputeMac(Bytes data);
        bool VerifyMac(Bytes data, Bytes tag);

    private:
        ABytes<SHA256_BLOCK_SIZE> ipad_key_{};
        ABytes<SHA256_BLOCK_SIZE> opad_key_{};
        EVP_MD_CTX *ctx_ = nullptr;
        bool key_set_ = false;

        void Reset();
};

#endif // HMAC_SHA256_H
