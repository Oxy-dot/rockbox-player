#include <sodium.h>
#include <sodium/crypto_aead_aes256gcm.h>
#include <sodium/crypto_aead_chacha20poly1305.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main(int argc, char *argv[])
{
    //this shit not available on my piece of shit :/
    //so im gonna use ChaCha20
    //if (crypto_aead_aes256gcm_is_available() == 0) {
      //  printf("not available\n");
        //return EXIT_FAILURE;
    //}
    //openssl rand -hex 32; 
    unsigned char *key = "ccc4e959982d6091e733c5a4724a344d0130111943aa2dd5515d15f4a6c3618";
    unsigned char messageToEncrypt[] = {
        0x00,
        0x00,
        0x01, // player unique number
        0x01,
        0x09,
        0xbc, // utc time
        0x00,
        0x01, // nonce
        0x01, //command
        // here can be reserved bytes for command
    };

    unsigned char *message = &(messageToEncrypt[0]);
    unsigned long long messageLength = (unsigned long long)sizeof(messageToEncrypt);

    unsigned char cipherText[messageLength + crypto_aead_chacha20poly1305_IETF_ABYTES];
    unsigned long long cipherTextLength;

    unsigned char nonce[crypto_aead_chacha20poly1305_IETF_NPUBBYTES];
    randombytes_buf(nonce, sizeof(nonce));

    //encrypt;
    crypto_aead_chacha20poly1305_ietf_encrypt(cipherText, &cipherTextLength, message, messageLength, NULL, 0, NULL, nonce, key);
    
    //decrypt
    unsigned char decryptedMessage[messageLength + 1];
    unsigned long long decryptedMessageLength = 0;
    int result =crypto_aead_chacha20poly1305_ietf_decrypt(decryptedMessage, &decryptedMessageLength, NULL, cipherText, cipherTextLength, NULL, 0, nonce, key);
    
    if (result == 0)
    {
        printf("decrypted message\n");
        for (int i = 0; i < decryptedMessageLength-1; i++) {
            printf("%02X-", decryptedMessage[i]);
        }
        printf("\n");
    }
    else
        printf("nasral debil\n");
    return EXIT_SUCCESS;
}
