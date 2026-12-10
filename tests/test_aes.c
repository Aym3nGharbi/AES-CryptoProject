/* Functional tests for the educational implementation; public NIST vectors. */
#include <stdio.h>
#include <string.h>
#define main aes_demo_main
#include "../src/cryptoAES.c"
#undef main

static int failures = 0;
static void check(int ok, const char *name) {
    printf("%s: %s\n", name, ok ? "PASS" : "FAIL");
    if (!ok) failures++;
}

static void test_fips_block(void) {
    const uint8_t key[16] = {0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0a,0x0b,0x0c,0x0d,0x0e,0x0f};
    const uint8_t pt[16] = {0x00,0x11,0x22,0x33,0x44,0x55,0x66,0x77,0x88,0x99,0xaa,0xbb,0xcc,0xdd,0xee,0xff};
    const uint8_t expected[16] = {0x69,0xc4,0xe0,0xd8,0x6a,0x7b,0x04,0x30,0xd8,0xcd,0xb7,0x80,0x70,0xb4,0xc5,0x5a};
    const uint8_t zero_iv[16] = {0};
    uint8_t out[16]; AES_CTX ctx;
    AES_EncryptInit(&ctx,key,zero_iv); AES_Encrypt(&ctx,pt,out);
    check(memcmp(out,expected,16)==0,"FIPS 197 AES-128 block encryption (zero IV)");
    AES_DecryptInit(&ctx,key,zero_iv); AES_Decrypt(&ctx,expected,out);
    check(memcmp(out,pt,16)==0,"FIPS 197 AES-128 block decryption (zero IV)");
}

static void test_nist_cbc(void) {
    const uint8_t key[16] = {0x2b,0x7e,0x15,0x16,0x28,0xae,0xd2,0xa6,0xab,0xf7,0x15,0x88,0x09,0xcf,0x4f,0x3c};
    const uint8_t iv[16] = {0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0a,0x0b,0x0c,0x0d,0x0e,0x0f};
    const uint8_t pt[32] = {0x6b,0xc1,0xbe,0xe2,0x2e,0x40,0x9f,0x96,0xe9,0x3d,0x7e,0x11,0x73,0x93,0x17,0x2a,0xae,0x2d,0x8a,0x57,0x1e,0x03,0xac,0x9c,0x9e,0xb7,0x6f,0xac,0x45,0xaf,0x8e,0x51};
    const uint8_t ct[32] = {0x76,0x49,0xab,0xac,0x81,0x19,0xb2,0x46,0xce,0xe9,0x8e,0x9b,0x12,0xe9,0x19,0x7d,0x50,0x86,0xcb,0x9b,0x50,0x72,0x19,0xee,0x95,0xdb,0x11,0x3a,0x91,0x76,0x78,0xb2};
    uint8_t out[32]; AES_CTX ctx;
    AES_EncryptInit(&ctx,key,iv); for(int i=0;i<32;i+=16) AES_Encrypt(&ctx,pt+i,out+i);
    check(memcmp(out,ct,32)==0,"SP 800-38A CBC encryption (two blocks)");
    AES_DecryptInit(&ctx,key,iv); for(int i=0;i<32;i+=16) AES_Decrypt(&ctx,ct+i,out+i);
    check(memcmp(out,pt,32)==0,"SP 800-38A CBC decryption (two blocks)");
}

static void test_padding_and_roundtrip(void) {
    const int sizes[] = {0, 1, 15, 16, 17, 127};
    const uint8_t key[16] = {0}, iv[16] = {0};
    for (size_t j=0;j<sizeof(sizes)/sizeof(sizes[0]);j++) {
        char text[128]; memset(text,'A',(size_t)sizes[j]); text[sizes[j]]='\0';
        int len=0; uint8_t *plain=add_padding(text,&len);
        if (!plain) { check(0,"allocation"); continue; }
        uint8_t *cipher=malloc((size_t)len), *out=malloc((size_t)len);
        if (!cipher || !out) { check(0,"allocation"); free(plain);free(cipher);free(out);continue; }
        AES_CTX enc,dec; AES_EncryptInit(&enc,key,iv); AES_DecryptInit(&dec,key,iv);
        for(int i=0;i<len;i+=16) AES_Encrypt(&enc,plain+i,cipher+i);
        for(int i=0;i<len;i+=16) AES_Decrypt(&dec,cipher+i,out+i);
        int n=remove_padding(out,len); char label[64];
        snprintf(label,sizeof(label),"PKCS#7 and roundtrip length %d",sizes[j]);
        check(n==sizes[j] && memcmp(out,text,(size_t)sizes[j])==0,label);
        free(plain);free(cipher);free(out);
    }
    uint8_t invalid[16]={0};
    check(remove_padding(invalid,16)==-1,"Reject zero padding");
    invalid[15]=2; invalid[14]=1;
    check(remove_padding(invalid,16)==-1,"Reject inconsistent padding");
    check(remove_padding(invalid,0)==-1,"Reject empty padded data");
    check(remove_padding(invalid,1)==-1,"Reject non-block length");
}

int main(void) {
    test_fips_block(); test_nist_cbc(); test_padding_and_roundtrip();
    printf("Failures: %d\n",failures); return failures ? 1 : 0;
}
