#include <sodium.h>
#include <sodium/crypto_aead_aes256gcm.h>

int main(int argc, char *argv[])
{
    //openssl rand -hex 32;
    
    unsigned char text = "975b56251a7b77ba6b026c63fdf69d4054fabf235766c2a4e9725252b3ada7a9";
    unsigned char cipherText = "Hello world";
    
    unsigned long long cipherTextLength = (unsigned long long)strlen(&cipherText);


    crypto_aead_aes256gcm_encrypt(cipherText, unsigned long long *clen_p, const unsigned char *m, unsigned long long mlen, const unsigned char *ad, unsigned long long adlen, const unsigned char *nsec, const unsigned char *npub, const unsigned char *k)

    return EXIT_SUCCESS;
}
