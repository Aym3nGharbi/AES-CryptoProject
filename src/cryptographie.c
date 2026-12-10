#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//fonction de cryptage
char *crypt(char *text,int n){
    //declaration de variables
    char *crypted;
    int i=0, diff_low, diff_up;
    //allocation de mémoire
    crypted = (char *)malloc(sizeof(char) * (strlen(text)+1));
    if (crypted == NULL) {
        printf("Erreur d'allocation de mémoire\n");
        return NULL;
    }
    //instructions
    while (text[i] != '\0'){
        if ('a' <= text[i] && text[i] <= 'z'){
            diff_low = 'z' - text[i];
            if (diff_low >= n)
                crypted[i] = text[i] + n;
            else
                crypted[i] = 'a' + n - diff_low - 1;
        }
        else if ('A' <= text[i] && text[i] <= 'Z'){
            diff_up = 'Z' - text[i];
            if(diff_up >= n)
                crypted[i] = text[i] + n;
            else
                crypted[i] = 'A' + n - diff_up - 1;
        }
        else
            crypted[i] = text[i];
        i++;
    }
    crypted[i] = '\0';
    return crypted;
}

//fonction de decryptage
char *decrypt(char *text, int n) {
    //declaration de variables
    char *decrypted;
    int i = 0, diff_low, diff_up;
    //allocation de mémoire
    decrypted = (char *)malloc(sizeof(char) * (strlen(text) + 1));
    if (decrypted == NULL) {
        printf("Erreur d'allocation de mémoire\n");
        return NULL;
    }
    //instructions
    while (text[i] != '\0') {
        if ('a' <= text[i] && text[i] <= 'z') {
            diff_low = text[i] - 'a';
            if (diff_low >= n)
                decrypted[i] = text[i] - n;
            else 
                decrypted[i] = 'z' - (n - diff_low - 1);
        } 
        else if ('A' <= text[i] && text[i] <= 'Z') {
            diff_up = text[i] - 'A';
            if (diff_up >= n)
                decrypted[i] = text[i] - n;
            else
                decrypted[i] = 'Z' - (n - diff_up - 1);
        } 
        else
            decrypted[i] = text[i];
        i++;
    }
    decrypted[i] = '\0';
    return decrypted;
}

// Interactive Caesar cipher demonstration.
int main(void) {
    char text[10000];
    int n;
    char choice;
    printf("Saisir le code a crypter/decrypter : ");
    if (fgets(text, sizeof(text), stdin) == NULL) return 1;
    text[strcspn(text, "\n")] = '\0';
    printf("Saisir la cle (1-25) : ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 25) {
        fprintf(stderr, "Invalid key; expected 1-25.\n");
        return 1;
    }
    printf("Choisir c pour crypter d pour decrypter : ");
    if (scanf(" %c", &choice) != 1) return 1;
    char *result;
    if (choice == 'c' || choice == 'C') result = crypt(text, n);
    else if (choice == 'd' || choice == 'D') result = decrypt(text, n);
    else {
        fprintf(stderr, "Invalid operation.\n");
        return 1;
    }
    if (result == NULL) return 1;
    printf("%s\n", result);
    free(result);
    return 0;
}
