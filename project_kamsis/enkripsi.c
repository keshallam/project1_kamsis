#include <stdio.h>
#include <string.h>

unsigned char key;
unsigned char iv = 12;

/* rotasi kiri */
unsigned char rotate_left(unsigned char c){
    return ((c << 1) | (c >> 7)) & 0xFF;
}

/* rotasi kanan */
unsigned char rotate_right(unsigned char c){
    return ((c >> 1) | (c << 7)) & 0xFF;
}

/* substitusi */
unsigned char substitute(unsigned char c){
    return (c + 11) % 256;
}

/* inverse substitusi */
unsigned char inverse_substitute(unsigned char c){
    return (c - 11 + 256) % 256;
}

/* permutasi nibble */
unsigned char permute(unsigned char c){
    return ((c & 0xF0) >> 4) | ((c & 0x0F) << 4);
}

/* satu round encrypt */
unsigned char round_encrypt(unsigned char c){

    c = c ^ key;
    c = rotate_left(c);
    c = substitute(c);
    c = permute(c);

    return c;
}

/* satu round decrypt */
unsigned char round_decrypt(unsigned char c){

    c = permute(c);
    c = inverse_substitute(c);
    c = rotate_right(c);
    c = c ^ key;

    return c;
}

int main(){

    char plaintext[100];
    unsigned char ciphertext[100];
    unsigned char decrypted[100];

    printf("Masukkan plaintext: ");
    fgets(plaintext, sizeof(plaintext), stdin);

    plaintext[strcspn(plaintext,"\n")] = 0;

    printf("Masukkan key (0-255): ");
    scanf("%hhu",&key);

    int len = strlen(plaintext);

    unsigned char prev = iv;

    printf("Ciphertext: ");

    /* ENCRYPT */
    for(int i=0;i<len;i++){

        unsigned char block = plaintext[i];

        /* CBC step */
        block = block ^ prev;

        /* 3 rounds encryption */
        for(int r=0;r<3;r++){
            block = round_encrypt(block);
        }

        ciphertext[i] = block;
        prev = block;

        printf("%02X", block);
    }

    printf("\n");

    /* DECRYPT */

    prev = iv;

    for(int i=0;i<len;i++){

        unsigned char block = ciphertext[i];

        /* reverse rounds */
        for(int r=0;r<3;r++){
            block = round_decrypt(block);
        }

        /* reverse CBC */
        block = block ^ prev;

        decrypted[i] = block;

        prev = ciphertext[i];
    }

    decrypted[len] = '\0';

    printf("Decrypt: %s\n", decrypted);

    return 0;
}