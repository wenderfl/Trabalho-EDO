#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "Imagem.h"
#include "Filtros.h"

/**
 * @brief Converte uma imagem para escala de cinza
 * 
 * @param img Ponteiro para a imagem a ser convertida
 */
void escalaDeCinzaImagem(Imagem *img){
   // AVISO(Filtros.c: Ainda não implementei a função 'escalaDeCinzaImagem'); //Retire esssa mensagem ao implementar a fução
    // Com você :)
    // if(img==NULL) 
    //     return;

    int altura = obtemAltura(img);
    int largura = obtemLargura(img);
  
    for (int i = 0;  i < altura; i++) {
        for (int l = 0; l < largura; l++) {
            Cor cinza = obtemCorPixel(img, i, l);
            int cinzaInt = (cinza.r + cinza.g + cinza.b)/3;
            cinza.r = cinzaInt;
            cinza.g = cinzaInt;
            cinza.b = cinzaInt;   

            recolorePixel(img, i, l, cinza);
        }
    }
}

/**
 * @brief Aplica o filtro Sobel a uma imagem
 * 
 * @param img Ponteiro para a imagem a ser filtrada
 */

int *gY(Imagem *img, Posicao pos, int largura, int altura){
    int corR = 0;
    int corG = 0;
    int corB = 0;

    int mult = 1;

    for(int i=0; i < 3; i++){
        if(i==1) 
            mult = 2;
        
        if( (pos.linha-1) >= 0 && (pos.coluna-1+i) >= 0 && largura > (pos.coluna - 1 + i) ){
            Cor pixel = obtemCorPixel(img, pos.linha-1, (pos.coluna-1+i));
            corR += (pixel.r)*mult;
            corG += (pixel.g)*mult;
            corB += (pixel.b)*mult;
        }

        if( (pos.linha+1) < altura && (pos.coluna - 1 + i) >= 0 && (pos.coluna - 1 + i) < largura){
            Cor pixel = obtemCorPixel(img, pos.linha+1, (pos.coluna-1+i));
            corR -= (pixel.r)*mult;
            corG -= (pixel.g)*mult;
            corB -= (pixel.b)*mult;
        }

        mult =1;
    }

    int *gy = calloc(3, sizeof(int));
    gy[0] = corR; 
    gy[1] = corG; 
    gy[2] = corB; 
    
    return gy;
}

int *gX(Imagem *img, Posicao pos, int largura, int altura){
    int corR = 0;
    int corG = 0;
    int corB = 0;

    int mult = 1;

    for(int i=0; i < 3; i++){
        if(i==1) 
            mult = 2;
    
        if ( altura > (pos.linha - 1 + i) && (pos.linha - 1 + i) >= 0 ) {

            // 1 COLUNA (esquerda)
            if ( (pos.coluna - 1) >= 0 ) {
                Cor pixel = obtemCorPixel(img, pos.linha - 1 + i, (pos.coluna - 1));
                corR += (pixel.r)*mult;
                corG += (pixel.g)*mult;
                corB += (pixel.b)*mult;
            }

            // 2 cOLUNA
            if ( (pos.coluna + 1) < largura ){
                Cor pixel = obtemCorPixel(img, pos.linha-1+i, (pos.coluna+1));
                corR -= (pixel.r)*mult;
                corG -= (pixel.g)*mult;
                corB -= (pixel.b)*mult;
                }

            }
            mult =1;
        }

    int *gx = calloc(3, sizeof(int));
    gx[0] = corR; 
    gx[1] = corG; 
    gx[2] = corB; 
    
    return gx;
}

void filtroSobel(Imagem *img){
    //AVISO(Filtros.c: Ainda não implementei a função 'filtroSobel'); //Retire esssa mensagem ao implementar a fução
    int altura = obtemAltura(img);
    int largura = obtemLargura(img);
    
    Imagem *novaImg = copiaImagem(img);

    for (int i = 0;  i < altura; i++) { // Coluna
        for (int l = 0; l < largura; l++) { // LINHA
            Posicao pos;
            pos.linha = i;
            pos.coluna = l;

            int *gy = gY(novaImg, pos, largura, altura);
            int *gx = gX(novaImg, pos, largura, altura);

            int g[3] = {
                sqrt( (gy[0]*gy[0]) + (gx[0]*gx[0]) ), 
                sqrt( (gy[1]*gy[1]) + (gx[1]*gx[1]) ),
                sqrt( (gy[2]*gy[2]) + (gx[2]*gx[2]) ),     
            };

            for(int j=0; j<3; j++){
                if(g[j] < 0) g[j]=0;
                if(g[j] > 255) g[j]=255;
            }

            Cor filtro;
            filtro.r = g[0];
            filtro.g = g[1];
            filtro.b = g[2];

            recolorePixel(img, i, l, filtro);
            free(gy);
            free(gx);
        }
    }


    liberaImagem(novaImg); 
}

/**
 * @brief Aplica o filtro Laplace a uma imagem
 * 
 * @param img Ponteiro para a imagem a ser filtrada
 */
void deteccaoBordasLaplace(Imagem *img) {
    //AVISO(Filtros.c: Ainda não implementei a função 'deteccaoBordasLaplace'); //Retire esssa mensagem ao implementar a fução
    int valores[8] = {
        0, -1, 0,
        -1, 0, -1,
        0, -1, 0,
    }

    int altura = obtemAltura(img);
    int largura = obtemLargura(img);
    Imagem *novaImg = copiaImagem(img);

    for (int i = 0;  i < altura; i++) { // Coluna
        for (int l = 0; l < largura; l++) { // LINHA


            for(int j=0; j<3; j++){
                if(g[j] < 0) g[j]=0;
                if(g[j] > 255) g[j]=255;
            }

            recolorePixel(img, i, l, filtro);
        }
    }


    liberaImagem(novaImg); 
}

/**
 * @brief Aplica um filtro personalizado a uma imagem
 * 
 * @param img Ponteiro para a imagem a ser filtrada
 */
void meuFiltro(Imagem *img){
    AVISO(Filtros.c: Ainda não implementei a função 'meuFiltro'); //Retire esssa mensagem ao implementar a fução

    // Com você :)
}