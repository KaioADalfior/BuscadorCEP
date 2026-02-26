#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

struct Buffer {
    char *dados;
    size_t tamanho;
};

size_t escrever_dados(void *ptr, size_t size, size_t nmemb, struct Buffer *b) {
    size_t novo_tamanho = b->tamanho + size * nmemb;
    b->dados = realloc(b->dados, novo_tamanho + 1);
    memcpy(&(b->dados[b->tamanho]), ptr, size * nmemb);
    b->tamanho = novo_tamanho;
    b->dados[b->tamanho] = 0; 
    return size * nmemb;
}

int main() {
    CURL *curl;
    CURLcode res;
    struct Buffer response = {malloc(0), 0};

    char cep[9];
    printf("Digite o CEP (apenas numeros): ");
    scanf("%8s", cep);

    char url[100];
    sprintf(url, "https://viacep.com.br/ws/%s/json/", cep);

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, escrever_dados);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

        res = curl_easy_perform(curl);

        if(res == CURLE_OK) {
            printf("\n--- Resultado da API ---\n%s\n", response.dados);
        }

        curl_easy_cleanup(curl);
    }

    free(response.dados);
    return 0;
}