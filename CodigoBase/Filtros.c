#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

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

Cor *valorAbsoluto(int *cor){
    for(int i=0; i<3; i++){
        if(cor[i] < 0) 
            cor[i]=(-1)*cor[i];
        if(cor[i] > 255) 
            cor[i]=255;
    }

    Cor *filtro = calloc(1, sizeof(Cor));
    filtro->r = cor[0];
    filtro->g = cor[1];
    filtro->b = cor[2];

    return filtro;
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

            int cor[3] = {
                sqrt( (gy[0]*gy[0]) + (gx[0]*gx[0]) ), 
                sqrt( (gy[1]*gy[1]) + (gx[1]*gx[1]) ),
                sqrt( (gy[2]*gy[2]) + (gx[2]*gx[2]) ),     
            };

            Cor *filtro = valorAbsoluto(cor);

            recolorePixel(img, i, l, *filtro);
            free(gy);
            free(gx);
            free(filtro);
        }
    }

    liberaImagem(novaImg); 
}

//Verifica se uma posição é válida
//Retorna true ou false
bool verificaPosicao(Posicao pos, int altura, int largura){
    if( (pos.linha >= 0) && (pos.coluna >= 0)){
        if( (pos.linha < altura) && (pos.coluna < largura))
            return true;
    }

    return false;
}

int *retValLaplace(Posicao pos, Imagem *img){
    int *cor = calloc(3, sizeof(int));
    int altura = obtemAltura(img);
    int largura = obtemLargura(img);
    
    int valores[3][3] = {
        {0, -1, 0},
        {-1, 4, -1},
        {0, -1, 0}
    };

    for(int i=0; i<3; i++){ //Linha
        for(int j=0; j<3; j++){ //coluna
            Posicao posMatriz;
            posMatriz.linha = pos.linha - 1 + i;
            posMatriz.coluna = pos.coluna - 1 + j;
            
            if( verificaPosicao(posMatriz, altura, largura) ){
                Cor pixel = obtemCorPixel(img, posMatriz.linha, posMatriz.coluna);
                cor[0] += (pixel.r)*valores[i][j];
                cor[1] += (pixel.g)*valores[i][j];
                cor[2] += (pixel.b)*valores[i][j];
            }
        }
    }

    return cor;
}

/**
 * @brief Aplica o filtro Laplace a uma imagem
 * 
 * @param img Ponteiro para a imagem a ser filtrada
 */
void deteccaoBordasLaplace(Imagem *img) {
    //AVISO(Filtros.c: Ainda não implementei a função 'deteccaoBordasLaplace'); //Retire esssa mensagem ao implementar a fução
    int altura = obtemAltura(img);
    int largura = obtemLargura(img);
    Imagem *novaImg = copiaImagem(img);

    for (int i = 0;  i < altura; i++) { // Coluna
        for (int l = 0 ; l < largura; l++) { // LINHA
            Posicao pos;
            pos.linha = i;
            pos.coluna = l;

            int *cor = retValLaplace(pos, novaImg);
            Cor *filtro = valorAbsoluto(cor);

            recolorePixel(img, i, l, *filtro);
            free(filtro);
            free(cor);
        }
    }

    liberaImagem(novaImg); 
}

// Aplica efeito esverdeado a imagem, similar a uma câmera/tv antiga
Cor *filtroVerde(Cor corFiltro, int linhas){
    //Cor corFlltro = obtemCorPixel(img, i, l);
    float corMedia = (corFiltro.r + corFiltro.g + corFiltro.b)/3;
    float corFLoat[3] ={corMedia, corMedia ,corMedia };

    //Efeito da linha de tv
    float valLinha = 0;

    if(linhas%2==0)
        valLinha = 0.75; 
    else
        valLinha = 1.0;

    corFLoat[0] = 0.25*valLinha*corMedia;
    corFLoat[1] = 1.15*valLinha*corMedia;
    corFLoat[2] = 0.25*valLinha*corMedia;
    
    int cor[3] = {(int)corFLoat[0], (int)corFLoat[1],(int)corFLoat[2]};

    return valorAbsoluto(cor);

    // corFlltro.r = corInt;
    // corFlltro.g = corInt;
    // corFlltro.b = corInt;
}

/**
 * @brief Aplica um filtro personalizado a uma imagem
 * 
 * @param img Ponteiro para a imagem a ser filtrada
 */
void meuFiltro(Imagem *img){
    //AVISO(Filtros.c: Ainda não implementei a função 'meuFiltro'); //Retire esssa mensagem ao implementar a fução

    int altura = obtemAltura(img);
    int largura = obtemLargura(img);

    float centroX = largura/2.0;
    float centroY = altura/2.0;

    float valEstica = 0.35;

    Imagem *novaImg = copiaImagem(img);

    for (int i = 0;  i < altura; i++) { // Coluna
        for (int l = 0 ; l < largura; l++) { // LINHA

            // distancias do centro da imagem
            float distCentroY = (i - centroY) / centroY;
            float distCentroX = (l - centroX) / centroX;
 
            // valor do efeito
            float esticamento = 1.0 + valEstica*( (distCentroY*distCentroY) + (distCentroX*distCentroX)); 
            
            //Posições
            float pY =  centroY + (distCentroY*esticamento)*centroY;
            float pX = centroX + (distCentroX*esticamento)*centroX;

            Posicao pos;
            pos.linha = (int)pY;
            pos.coluna = (int)pX;

            if( verificaPosicao(pos, altura, largura) ){
                Cor filtro = obtemCorPixel(novaImg, pY,pX);

                Cor *corEfeito = filtroVerde(filtro, i);

                recolorePixel(img, i, l, *corEfeito);
                free(corEfeito);
               // free(cor);
            }else{
                Cor filtro;
                filtro.r = 0;
                filtro.g = 0;
                filtro.b = 0;
                recolorePixel(img, i, l, filtro);
            }


        }
    }

    liberaImagem(novaImg); 
}