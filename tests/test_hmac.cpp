#include <gtest/gtest.h>

#include "hmac_sha256.h"
#include "test_hex_utils.h"

using test_utils::BytesToHex;
using test_utils::HexToBytes;

TEST(HmacSha256, Rfc4231TestCase1)
{
    auto key = HexToBytes("0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b");
    auto data = HexToBytes("4869205468657265");
    auto expected = HexToBytes("b0344c61d8db38535ca8afceaf0bf12b"
                               "881dc200c9833da726e9376c2e32cff7");

    HmacSha256 hmac;
    hmac.SetKey(key);
    auto tag = hmac.ComputeMac(data);

    EXPECT_EQ(BytesToHex(tag), BytesToHex(expected));
}

TEST(HmacSha256, Rfc4231TestCase2)
{
    auto key = HexToBytes("4a656665");
    auto data = HexToBytes("7768617420646f2079612077616e7420"
                           "666f72206e6f7468696e673f");
    auto expected = HexToBytes("5bdcc146bf60754e6a042426089575c7"
                               "5a003f089d2739839dec58b964ec3843");

    HmacSha256 hmac;
    hmac.SetKey(key);
    auto tag = hmac.ComputeMac(data);

    EXPECT_EQ(BytesToHex(tag), BytesToHex(expected));
}

TEST(HmacSha256, IncrementalAddBlock)
{
    auto key = HexToBytes("0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b");
    auto data = HexToBytes("4869205468657265");
    auto expected = HexToBytes("b0344c61d8db38535ca8afceaf0bf12b"
                               "881dc200c9833da726e9376c2e32cff7");

    HmacSha256 hmac;
    hmac.SetKey(key);
    hmac.MacAddBlock(VBytes(data.begin(), data.begin() + 4));
    hmac.MacAddBlock(VBytes(data.begin() + 4, data.end()));
    auto tag = hmac.MacFinalize();

    EXPECT_EQ(BytesToHex(tag), BytesToHex(expected));
}

TEST(HmacSha256, VerifyMac)
{
    auto key = HexToBytes("0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b");
    VBytes data(40, std::byte{0xAB});

    HmacSha256 hmac;
    hmac.SetKey(key);
    auto tag = hmac.ComputeMac(data);

    EXPECT_EQ(tag.size(), SHA256_DIGEST_SIZE);
    EXPECT_TRUE(hmac.VerifyMac(data, tag));
}

TEST(HmacSha256, BitFlipDetection)
{
    auto key = HexToBytes("0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b0b");
    VBytes data(40, std::byte{0xAB});

    HmacSha256 hmac;
    hmac.SetKey(key);
    auto tag = hmac.ComputeMac(data);

    auto modified = data;
    modified[0] ^= std::byte{0x01};

    EXPECT_FALSE(hmac.VerifyMac(modified, tag));
}
